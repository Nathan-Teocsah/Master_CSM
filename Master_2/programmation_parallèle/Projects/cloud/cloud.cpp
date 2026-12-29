#include <iostream>
#include <vector>
#include <array>
#include <random>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <string>
#include <sys/ioctl.h>
#include <unistd.h>
#include "cloud.h"
using namespace std;


/*======== CLOUD ==========*/
cloud_particle::cloud_particle():cloud(vector<particule>(1)),
                                force(vector<vector<vect3>>(0)),
                                time(0), R(1), M_total(1), dt(0),
                                energie_cinetique(vect(0)),
                                energie_potentielle(vect(0)),
                                force_computed(vector<vector<bool>>(0)){};

cloud_particle::cloud_particle(int N, const double dt, const double epsilon, const double R, const double M_total):
                                            ens_particule(vector<double>(10*N,0)),
                                            cloud(vector<particule>(N)),
                                            force(vector<vector<vect3>>(N)),
                                            time(0),R(R),M_total(M_total),dt(dt),epsilon(epsilon),
                                            energie_cinetique(vect(1,0.0)),
                                            energie_potentielle(vect(0)),
                                            force_computed(vector<vector<bool>>(N)){
    for (int i=0;i<N;i++){
        force[i] = vector<vect3>(i+1,vect3(0.0));
        force_computed[i] = vector<bool>(i+1,false);
    }
    // Générateur aléatoire
    random_device rd;
    mt19937_64 gen(rd());
    uniform_real_distribution<double> U(0.0, 1.0);
    uniform_real_distribution<double> V(-1.0, 1.0);

    double masse = M_total/N;
    for (int i = 0; i < N; i++) {
        cloud[i].init(ens_particule.data()+10*i);
        cloud[i].m() = masse;

        double r = R * cbrt(U(gen));
        double phi = 2.0 * M_PI * U(gen);
        double cos_theta = V(gen);

        double sin_theta = sqrt(1.0 - cos_theta*cos_theta);
        cloud[i].x() = r * sin_theta * cos(phi);
        cloud[i].y() = r * sin_theta * sin(phi);
        cloud[i].z() = r * cos_theta;
    }

    dist_mean = 0.0;
    for (int i = 0; i < N; i++){
        (*this).Compute_acceleration(i);
        for (int j=0; j<i;j++){
            double norme2 = (cloud[i].r()-cloud[j].r()).norm2();
            dist_mean += sqrt(norme2);
            if (norme2 > dist2_max)
                dist2_max = norme2;
        }
    }

    (*this).Compute_potentiel();
};

void cloud_particle::Compute_cinetic(){
    int N = cloud.size();
    double cin=0;
    for (int i=0;i<N;i++){
        cin += 0.5*cloud[i].m()*cloud[i].v().norm2();
    }
    energie_cinetique.push_back(cin);
};

void cloud_particle::Compute_potentiel(){
    int N = cloud.size();
    double cpot=0;
    double epsilon_carre = epsilon*epsilon;
    for (int i=0;i<N;i++)
        for (int j=0;j<i;j++){
            double coef = (cloud[i].r()-cloud[j].r()).norm2();
            cpot -= cloud[i].m()*cloud[j].m()*G/sqrt(coef+epsilon_carre);
        }
    energie_potentielle.push_back(cpot);
};

void cloud_particle::Compute_Force(const int I, const int J){
    if (force_computed[I][J])
        return;
    const double epsilon_carre = epsilon*epsilon;
    const auto& dist = cloud[J].r()-cloud[I].r();
    double norme2 = dist.norm2();
    double r2 = norme2+epsilon_carre;
    double inv = 1/sqrt(r2);
    double inv3 = inv*inv*inv;
    force[I][J] = G*cloud[I].m()*cloud[J].m()*dist*inv3;
    force_computed[I][J] = true;  
    dist_mean += sqrt(norme2);
    if (norme2>dist2_max)  
        dist2_max = norme2;
};

void cloud_particle::Compute_acceleration(int i){
    int N = cloud.size();
    int i_debut = i;
    int i_fin = i+1;
    if (i==-1){
        i_debut = 0;
        i_fin = N;
    }

    for (i=i_debut;i<i_fin;i++){
        cloud[i].a().set(0.0);
        for (int j=0;j<i;j++){
            (*this).Compute_Force(i,j);
            cloud[i].a() += force[i][j];
        }
        for (int j=i+1;j<N;j++){
            (*this).Compute_Force(j,i);
            cloud[i].a() -= force[j][i];
        }
        cloud[i].a() /= cloud[i].m();
    }
};

void cloud_particle::reset_force(){
    int N = force.size();
    for (int i=0;i<N;i++)
        for (int j=0;j<i;j++)
        force_computed[i][j] = false;
};

void cloud_particle::invariant_vector(){
    int N = size();
    vect3 mov_quant, cinetic_mom;
    for (int i=0; i< N; i++){
        mov_quant += cloud[i].m()*cloud[i].v();
        cinetic_mom += cloud[i].m()*(cloud[i].r()^cloud[i].v());
    }

    if (cinetic_moment.size()==0){
        cinetic_mom0 = cinetic_mom;
        mov_quant0 = mov_quant;
    }
    cinetic_moment.push_back((cinetic_mom-cinetic_mom0).norm());
    movement_quantity.push_back((mov_quant-mov_quant0).norm());
}

void cloud_particle::update(){
    int N = cloud.size();
    dist2_max = 0.0;
    dist_mean = 0.0;
    // Calcul des nouvelles positions
    vector<vect3> v12(N);
    for (int i=0;i<N;i++){
        v12[i] = cloud[i].v() + 0.5*dt*cloud[i].a();
        cloud[i].r() += dt*v12[i];
    }
    reset_force();
    Compute_acceleration();
    for (int i=0;i<N;i++)
        cloud[i].v() = v12[i] + 0.5*dt*cloud[i].a();

    Compute_cinetic();
    Compute_potentiel();
    invariant_vector();
    time += dt;
    RayonRMS.push_back(rayon_rms());
}; 

double cloud_particle::rayon_rms(){
    int N = cloud.size();
    double M = 0.0;
    vect3 r_CM(0.0);

    // Calcul du centre de masse
    for(int i = 0; i < N; i++){
        double mi = cloud[i].m();
        M += mi;
        r_CM += mi * cloud[i].r();
    }

    r_CM /= M;
    // Calcul du rayon quadratique moyen
    double somme = 0.0;

    for(int i = 0; i < N; i++)
        somme += cloud[i].m()* (cloud[i].r() - r_CM).norm2();

    return sqrt(somme / M);
};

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


double cloud_particle::d_max(){return sqrt(dist2_max);}
double cloud_particle::d_mean(){return dist_mean/cloud.size();}


particule& cloud_particle::operator[](int i){
    return cloud[i];
};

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

void cloud_particle::save(){
    save(energie_cinetique,"Energie cinetique");
    save(energie_potentielle, "Energie potentielle");
    save(energie_potentielle+energie_cinetique, "Energie totale");
    save(RayonRMS, "Rayon RMS");
    save(movement_quantity, "Quantite de mouvement");
};