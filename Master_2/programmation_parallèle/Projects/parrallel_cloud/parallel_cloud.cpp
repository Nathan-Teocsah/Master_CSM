#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <string>
#include <sys/ioctl.h>
#include <unistd.h>
#include "mpi.h"
#include "parallel_cloud.h"
using namespace std;


/*======== CLOUD ==========*/

// ------------ INITIALISATION --------------------

cloud_particle::cloud_particle(int N, const double dt, const double epsilon, const double R, const double M_total):
                                            time(0),R(R),M_total(M_total),dt(dt),
                                            epsilon(epsilon),
                                            energie_cinetique(vect(1,0.0)),
                                            energie_potentielle(vect(0)){
    const int N_total = N;
    MPI_Comm_size(MPI_COMM_WORLD, &P);
    MPI_Comm_rank(MPI_COMM_WORLD, &rang_mpi);
    recv_mpi = (rang_mpi - 1 + P) % P;
    send_mpi = (rang_mpi + 1) % P;
    num_tampon = rang_mpi;

    // Répartition équilibrée des particules
    const int N_local = N_total / P + (rang_mpi < N_total % P ? 1 : 0);

    // Taille maximale d'un bloc
    const int N_max = (N_total + P - 1) / P;
    taille_tampon = N_local;

    // Dimensionnement réel des vecteurs
    ens_particule.resize(10 * N_local, 0.0);
    cloud.resize(N_local);
    v12.resize(N_local);
    cloud_tampon.resize(N_max);
    donnees_tampon.resize(4 * N_max, 0.0); // contient les positions et la masse (utile pour accélération, potentielle)

    // Masse identique pour toutes les particules
    double masse = M_total / N_total;
    epsilon_carre = epsilon * epsilon;

    // Générateur aléatoire
    random_device rd;
    mt19937_64 gen(rd());
    uniform_real_distribution<double> U(0.0, 1.0);
    uniform_real_distribution<double> V(-1.0, 1.0);

    for (int i = 0; i < N_local; i++) {
        cloud[i].init(ens_particule.data()+10*i);
        cloud[i].m() = masse;

        double r = R * cbrt(U(gen));
        double phi = 2.0 * M_PI * U(gen);
        double cos_theta = V(gen);

        double sin_theta = sqrt(1.0 - cos_theta*cos_theta);
        cloud[i].x() = r * sin_theta * cos(phi);
        cloud[i].y() = r * sin_theta * sin(phi);
        cloud[i].z() = r * cos_theta;

        // Ensuite on copie les valeurs calculés dans le tampon
        double* debut = ens_particule.data() + 10*i;
        copy(debut, debut + 3, donnees_tampon.data() + 4*i);// ajout des coordonnées
        donnees_tampon[4*i+3] = *(debut+9); // ajout de la masse
        // synchronisation avec cloud_particule
        cloud_tampon[i].init(donnees_tampon.data()+4*i, true);
    }
    for (int i=N_local; i<N_max;i++)
        cloud_tampon[i].init(donnees_tampon.data()+4*i, true);
    
    // on initialise l'énergie potentielle
    cpot = 0;
    Algorithme_Anneau({&cloud_particle::Compute_tampon_acceleration,&cloud_particle::Compute_tampon_potentiel});
    // on enregistre l'énergie potentielle    
    energie_potentielle.push_back(cpot);
};


//---------------------- CALCUL DE FORCES ET ACCELERATIONS ------------------------------------

void cloud_particle::Compute_Force(const int I, const int J){
    const auto& dist = cloud_tampon[J].r()-cloud[I].r(); // On calcul les forces entre le tampon et le bloc géré par le processus rang_mpi
    double norme2 = dist.norm2();
    double r2 = norme2+epsilon_carre;
    double inv = 1/sqrt(r2);
    double inv3 = inv*inv*inv;

    force = G*cloud_tampon[J].m()*dist*inv3; 
    // la masse de cloud[I] n'est pas présente car on divise juste après par celle ci
};

void cloud_particle::Compute_tampon_acceleration(){
    int N = cloud.size();

    if (rang_mpi!=num_tampon){
        for (int i=0;i<N;i++)
            for (int j=0;j<taille_tampon;j++){
                Compute_Force(i,j);
                cloud[i].a() += force;
            }
        return;
    }

    for (int i=0;i<N;i++){
        for (int j=0;j<i;j++){
            Compute_Force(i,j);
            cloud[i].a() += force;
        }
        for (int j=i+1;j<N;j++){
            Compute_Force(i,j);
            cloud[i].a() += force;
        }
    }
};


//---------------- CALCUL DE L'ENERGIE POTENTIELLE ET CINETIQUE ---------------------
void cloud_particle::Compute_tampon_potentiel(){
    int N = cloud.size();

    if (rang_mpi < num_tampon)
        return;

    if (rang_mpi==num_tampon)
        for (int i=0;i<N;i++)
            for (int j=0;j<i;j++){
                double coef = (cloud[i].r()-cloud[j].r()).norm2();
                cpot -= cloud[i].m()*cloud_tampon[j].m()*G/sqrt(coef+epsilon_carre);
            }
    else
        for (int i=0;i<N;i++)
            for (int j=0;j<taille_tampon;j++){
                double coef = (cloud[i].r()-cloud_tampon[j].r()).norm2();
                cpot -= cloud[i].m()*cloud_tampon[j].m()*G/sqrt(coef+epsilon_carre);
            }
};

void cloud_particle::Compute_cinetic(){
    int N = size();
    double cin=0;
    for (int i=0;i<N;i++){
        cin += 0.5*cloud[i].m()*cloud[i].v().norm2();
    }
    energie_cinetique.push_back(cin);
};

//-------------- CALCUL DE LA QUANTITE DE MOUVEMENT et DU MOMENT CINETIQUE -------------------

void cloud_particle::invariant_vector(){
    int N = size();
    vect3 mov_quant, cinetic_mom;
    vect3 loc_mov_quant, loc_cinetic_mom;
    for (int i=0; i< N; i++){
        loc_mov_quant += cloud[i].m()*cloud[i].v();
        loc_cinetic_mom += cloud[i].m()*(cloud[i].r()^cloud[i].v());
    }

    MPI_Allreduce(loc_mov_quant.data(), mov_quant.data(),
                    3,
                    MPI_DOUBLE,
                    MPI_SUM,
                    MPI_COMM_WORLD);
    MPI_Allreduce(loc_cinetic_mom.data(), cinetic_mom.data(),
                    3,
                    MPI_DOUBLE,
                    MPI_SUM,
                    MPI_COMM_WORLD);
    if (cinetic_moment.size()==0){
        cinetic_mom0 = cinetic_mom;
        mov_quant0 = mov_quant;
    }
    cinetic_moment.push_back((cinetic_mom-cinetic_mom0).norm());
    movement_quantity.push_back((mov_quant-mov_quant0).norm());
}


//------------------------ ALGORITHME EN ANNEAU ------------------------

void cloud_particle::Algorithme_Anneau(vector<void (cloud_particle::*)()> Operateurs){
    for (auto operateur : Operateurs)
        (this->*operateur)();
    // Algorithme en anneau
    int n_max = donnees_tampon.size();
    for (int k=0; k<P-1;k++){
        //D'abord on récupère les infos
        MPI_Sendrecv_replace(donnees_tampon.data(), n_max, MPI_DOUBLE,
                            send_mpi, 0,
                            recv_mpi, 0,
                            MPI_COMM_WORLD, MPI_STATUS_IGNORE
                            );
        //Ensuite on récupère la taille du vecteur et le numéro du tampon
        int info[2] = {taille_tampon, num_tampon};
        MPI_Sendrecv_replace(info, 2, MPI_INT,
                            send_mpi, 0,
                            recv_mpi, 0,
                            MPI_COMM_WORLD, MPI_STATUS_IGNORE
                            );
        taille_tampon = info[0];
        num_tampon = info[1];
        // Puis on applique nos opérateurs sur le tampon
        for (auto operateur : Operateurs)
            (this->*operateur)();
    }
    // A ce niveau là donnees_tampon initialisé par rang_mpi est juste avant dans recv_mpi, 
    
    // on remet tout le monde en face pour une mise à jour des tampons :
    //D'abord on récupère les infos
    /*
    MPI_Sendrecv_replace(donnees_tampon.data(), n_max, MPI_DOUBLE,
                        send_mpi, 0,
                        recv_mpi, 0,
                        MPI_COMM_WORLD, MPI_STATUS_IGNORE
                        );
    //Ensuite on récupère la taille du vecteur et le numéro du tampon
    int info[2] = {taille_tampon, num_tampon};
    MPI_Sendrecv_replace(info, 2, MPI_INT,
                        send_mpi, 0,
                        recv_mpi, 0,
                        MPI_COMM_WORLD, MPI_STATUS_IGNORE
                        );
    taille_tampon = info[0];
    num_tampon = info[1];*/    
};


//---------------------- MISE A JOUR DU NUAGE DE PARTICULE -----------------------
void cloud_particle::update(){
    int N = cloud.size();
    //on initialise l'énergie potentielle :
    cpot = 0;
    // On remet à jour le tampon
    taille_tampon = size();
    num_tampon = rang_mpi;
    // Calcul des nouvelles positions
    for (int i=0;i<N;i++){
        v12[i] = cloud[i].v() + 0.5*dt*cloud[i].a();
        cloud[i].r() += dt*v12[i];
        cloud[i].a().set(0.0);
        cloud_tampon[i].r() = cloud[i].r();
        cloud_tampon[i].m() = cloud[i].m();
    }
    // Calcul de l'accélération et de l'énergie potentielle par l'algorithme en anneau
    Algorithme_Anneau({&cloud_particle::Compute_tampon_acceleration, &cloud_particle::Compute_tampon_potentiel});
    // On met à jours les vitesses :
    for (int i=0;i<N;i++)
        cloud[i].v() = v12[i] + 0.5*dt*cloud[i].a();
    
    // enregistre l'énergie potentielle :
    energie_potentielle.push_back(cpot);

    invariant_vector();
    Compute_cinetic();
    compute_rayon_rms();
    time += dt;
}; 



// --------------- Calcul du Rayon RMS --------------------------

void cloud_particle::Centre_mass_tampon(){
    // Calcul du centre de masse
    for (int i = 0; i < taille_tampon; i++) 
        r_CM += cloud_tampon[i].m() * cloud_tampon[i].r();
}

void cloud_particle::compute_rayon_rms(){
    // Calcul du centre de masse
    r_CM.set(0.0);
    Algorithme_Anneau({&cloud_particle::Centre_mass_tampon});    
    r_CM /= M_total;

    // Calcul du rayon quadratique moyen
    double somme_loc = 0.0;
    double somme = 0.0;
    int N = cloud.size();
    for(int i = 0; i < N; i++)
        somme_loc += cloud[i].m()* (cloud[i].r() - r_CM).norm2();
    

    MPI_Reduce(&somme_loc, &somme, 1, MPI_DOUBLE,
                MPI_SUM,
                0,              // Résultat sur le rang 0
                MPI_COMM_WORLD);

    if (rang_mpi!=0)
        return;

    RayonRMS.push_back(sqrt(somme / M_total));
};

double cloud_particle::rayon_rms(){return RayonRMS.back();};








//------------------ FONCTION D'AFFICHAGES ET ACCESSEURS -----------------------------

int cloud_particle::size(){return cloud.size();};

double cloud_particle::t(){return time;};


void taille_terminal(int& lignes, int& colonnes) {
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);

    lignes = w.ws_row;
    colonnes = w.ws_col;
}
void cloud_particle::affiche_terminal() {
    double xmin = -1;
    double xmax = 1;
    double ymin = -1;
    double ymax = 1;    

    int lignes, colonnes;
    taille_terminal(lignes, colonnes);

    // On réserve de la place pour les bordures
    int ny = lignes - 5;

    // Deux projections côte à côte
    int nx = (colonnes - 6) / 4;

    double stepx = (xmax - xmin) / nx;
    double stepy = (ymax - ymin) / ny;

    vector<unsigned char> graph(2*nx*ny, 0);

    int n = size();

    for (int i = 0; i < n; i++) {

        // Projection dans le plan (xy)
        if (cloud[i].x() >= xmin && cloud[i].x() <= xmax &&
            cloud[i].y() >= ymin && cloud[i].y() <= ymax) {

            int I = min(nx-1, int((cloud[i].x()-xmin)/stepx));
            int J = min(ny-1, int((cloud[i].y()-ymin)/stepy));

            graph[I+nx*J] = 1;
        }

        // Projection dans le plan (xz)
        if (cloud[i].x() >= xmin && cloud[i].x() <= xmax &&
            cloud[i].z() >= ymin && cloud[i].z() <= ymax) {

            int I = min(nx-1, int((cloud[i].x()-xmin)/stepx));
            int J = min(ny-1, int((cloud[i].z()-ymin)/stepy));

            graph[nx*ny+I+nx*J] = 1;
        }
    }

    // Les processus autres que 0 envoient leur graphique
    if (rang_mpi != 0) {
        MPI_Send(
            graph.data(), 2*nx*ny, MPI_UNSIGNED_CHAR,
            0, 2, MPI_COMM_WORLD
        );
        return;
    }

    // Réception des graphiques des autres processus
    vector<unsigned char> graph_mpi(2*nx*ny);

    for (int r = 1; r < P; r++) {
        MPI_Recv(
            graph_mpi.data(), 2*nx*ny, MPI_UNSIGNED_CHAR,
            r, 2, MPI_COMM_WORLD, MPI_STATUS_IGNORE
        );
        // Fusion des graphiques 
        for (int i = 0; i < 2*nx*ny; i++)
            graph[i] = graph[i] || graph_mpi[i];
    }

    // Affichage
    cout << "Projection dans le plan xy (à gauche) et xz (à droite)" << endl;
    for (int i = 0; i < 2*(nx+1); i++)
        cout << "--";
    cout << endl;
    for (int j = 0; j < ny; j++) {
        cout << "|";
        for (int i = 0; i < nx; i++) {
            if (graph[i+nx*j])
                cout << "-X";
            else
                cout << "  ";
        }
        cout << "||";
        for (int i = 0; i < nx; i++) {
            if (graph[nx*ny+i+nx*j])
                cout << "-X";
            else
                cout << "  ";
        }
        cout << "|" << endl;
    }
    for (int i = 0; i < 2*(nx+1); i++)
        cout << "--";
    cout << endl;
};





//------------------------ ENREGISTREMENT DE DONNEES --------------------------

void cloud_particle::save(const vect& valeurs, const std::string& title){

    if (valeurs.empty()){
        cerr << "Le vecteur '"<<title<< "' est vide !" << endl;
        return;
    }

    // Écriture des données
    std::string new_title = "results/"+title;
    ofstream fichier(new_title);

    if (!fichier){
        cerr << "Impossible de créer donnees.dat" << endl;
        return;
    }

    for (int i = 0; i < valeurs.size(); i++)
        fichier << i << " " << setprecision(17) << valeurs[i] << endl;
    fichier.close();
};

void cloud_particle::save(){
    int taille = energie_cinetique.size();
    vect cinetique_mpi(taille);
    MPI_Reduce(energie_cinetique.data(),
                cinetique_mpi.data(),
                taille,              // Nombre de composantes
                MPI_DOUBLE,
                MPI_SUM,
                0,              // Résultat sur le rang 0
                MPI_COMM_WORLD);
    
    vect potentiel_mpi(taille);
    MPI_Reduce(energie_potentielle.data(),
                potentiel_mpi.data(),
                taille,              // Nombre de composantes
                MPI_DOUBLE,
                MPI_SUM,
                0,              // Résultat sur le rang 0
                MPI_COMM_WORLD);
    if (rang_mpi!=0)
        return;
    save(cinetique_mpi,"Energie cinetique");
    save(potentiel_mpi, "Energie potentielle");
    save(cinetique_mpi+potentiel_mpi, "Energie totale");
    save(RayonRMS, "Rayon RMS");
    save(cinetic_moment, "Moment cinetique");
    save(movement_quantity, "Quantite de mouvement");
};

