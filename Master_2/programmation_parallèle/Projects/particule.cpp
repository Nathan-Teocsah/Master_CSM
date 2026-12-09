#include <iostream>
#include <vector>
#include <array>
#include <random>
#include <cmath>
#include <open3d/Open3D.h>
#include <fstream>
#include <cstdlib>
#include <iomanip>
#include <string>
#include "particule.h"
using namespace std;

/*======== VECTEUR ===========*/
vect::vect(const int n,const double d):vector<double>(n,d){};
vect::vect(const int n):vector<double>(n){};
vect::vect(const vect& v):vector<double>(v){};
vect::vect(const vector<double>& v):vector<double>(v){};

vect vect::operator+(const vect& v1) const{
    if (v1.size()!=(*this).size())
        throw "addition de vecteur de taille différente";
    int N = (*this).size();
    vect result(N);
    for (int i=0;i<N;i++)
        result[i] = (*this)[i]+v1[i];
    return result;
};
vect vect::operator-(const vect& v1) const{
    if (v1.size()!=(*this).size())
        throw "soustraction de vecteur de taille différente";
    int N = (*this).size();
    vect result(N);
    for (int i=0;i<N;i++)
        result[i] = (*this)[i]-v1[i];
    return result;
};
vect vect::operator*(const double lambda) const{
    int N = (*this).size();
    vect result(N);
    for (int i=0;i<N;i++)
        result[i] = lambda*(*this)[i];
    return result;    
};
vect operator*(const double lambda, const vect& v){
    return v*lambda;
};
vect vect::operator/(const double lambda) const{
    int N = (*this).size();
    vect result(N);
    for (int i=0;i<N;i++)
        result[i] = (*this)[i]/lambda;
    return result;    
};

vect& vect::operator+=(const vect& v1){
    (*this) = (*this)+v1;
    return *(this);    
};


vect& vect::operator-=(const vect& v1){
    (*this) = (*this)-v1;
    return *(this);    
};

vect& vect::operator/=(const double lambda){
    (*this) = (*this)/lambda;
    return *(this);    
};


double vect::norm2() const{
    double Norm = 0;
    int N = (*this).size();
    for (int i=0;i<N;i++)
        Norm += (*this)[i]*(*this)[i];
    return Norm;
};

double vect::norm() const{
    return sqrt((*this).norm2());
};

/*======== VECTEUR 3D ==========*/
vect3::vect3():array<double,3>{0,0,0}{};
vect3::vect3(const double d):array<double,3>{d,d,d}{};
vect3::vect3(const vect3& v):array<double,3>(v){};
vect3::vect3(const array<double,3>& v):array<double,3>(v){};

vect3 vect3::operator+(const vect3& v1) const{
    vect3 result;
    for (int i=0;i<3;i++)
        result[i] = (*this)[i]+v1[i];
    return result;
};
vect3 vect3::operator-(const vect3& v1) const{
    vect3 result;
    for (int i=0;i<3;i++)
        result[i] = (*this)[i]-v1[i];
    return result;
};
vect3 vect3::operator*(const double lambda) const{
    vect3 result;
    for (int i=0;i<3;i++)
        result[i] = lambda*(*this)[i];
    return result;    
};
vect3 operator*(const double lambda, const vect3& v){
    return v*lambda;
};
vect3 vect3::operator/(const double lambda) const{
    vect3 result;
    for (int i=0;i<3;i++)
        result[i] = (*this)[i]/lambda;
    return result;    
};

vect3& vect3::operator+=(const vect3& v1){
    (*this) = (*this)+v1;
    return *(this);    
};


vect3& vect3::operator-=(const vect3& v1){
    (*this) = (*this)-v1;
    return *(this);    
};

vect3& vect3::operator/=(const double lambda){
    (*this) = (*this)/lambda;
    return *(this);    
};


double vect3::norm2() const{
    double Norm = 0;
    for (int i=0;i<3;i++)
        Norm += (*this)[i]*(*this)[i];
    return Norm;
};

double vect3::norm() const{
    return sqrt((*this).norm2());
};

/*======== PARTICULE ==========*/
particule::particule():dim(3),r_p(vect3(0.0)),v_p(vect3(0.0)),a_p(vect3(0.0)),M(0){};
particule::particule(const vect3& r, const vect3& v, const vect3& a, const double m, const int dim):r_p(r),v_p(v),a_p(a), M(m), dim(dim){};
particule::particule(const particule& part):r_p(part.r_p),v_p(part.v_p),a_p(part.a_p),M(part.M),dim(part.dim){};

double& particule::m(){return M;};

double& particule::x(){return r_p[0];};
double& particule::y(){return r_p[1];};
double& particule::z(){return r_p[2];};

double& particule::vx(){return v_p[0];};
double& particule::vy(){return v_p[1];};
double& particule::vz(){return v_p[2];};

double& particule::ax(){return a_p[0];};
double& particule::ay(){return a_p[1];};
double& particule::az(){return a_p[2];};

vect3& particule::r(){return r_p;};
vect3& particule::v(){return v_p;};
vect3& particule::a(){return a_p;};

/*======== CLOUD ==========*/
cloud_particle::cloud_particle():cloud(vector<particule>(1)),
                                force(vector<vector<vect3>>(0)),
                                time(0), R(1), M_total(1), dt(0),
                                energie_cinetique(vect(0)),
                                energie_potentielle(vect(0)),
                                force_computed(vector<vector<bool>>(0)){};

cloud_particle::cloud_particle(const int N, const double dt, const double R, const double M_total):cloud(vector<particule>(N)),
                                            force(vector<vector<vect3>>(N)),
                                            time(0),R(R),M_total(M_total),dt(dt),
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
    int i_debut,i_fin;
    if (i==-1){
        i_debut = 0;
        i_fin = N;
    }
    else{
        i_debut = i;
        i_fin = i+1;
    }

    for (i=i_debut;i<i_fin;i++){
        cloud[i].a() = vect3(0.0);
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
    (*this).reset_force();
    (*this).Compute_acceleration();
    for (int i=0;i<N;i++)
        cloud[i].v() = v12[i] + 0.5*dt*cloud[i].a();

    (*this).Compute_cinetic();
    (*this).Compute_potentiel();
    time += dt;
    RayonRMS.push_back((*this).rayon_rms());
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

void cloud_particle::afficher_graphique(const vect& valeurs, const std::string& title){

    if (valeurs.empty()){
        cerr << "Le vecteur est vide !" << endl;
        return;
    }

    // Écriture des données
    ofstream fichier("donnees.dat");

    if (!fichier){
        cerr << "Impossible de créer donnees.dat" << endl;
        return;
    }

    for (int i = 0; i < valeurs.size(); i++)
        fichier << i << " "
                << setprecision(17) << valeurs[i] << endl;

    fichier.close();

    // Création du script Gnuplot
    ofstream script("graphique.gnuplot");

    script << "set title '" << title << "'\n";
    script << "set xlabel 'Indice'\n";
    script << "set ylabel 'Valeur'\n";
    script << "set grid\n";

    script << "plot 'donnees.dat' using 1:2 "
           << "with linespoints linewidth 2 notitle\n";

    script.close();

    // Affichage
    int resultat = system("gnuplot -persist graphique.gnuplot");

    if (resultat != 0)
        cerr << "Erreur lors du lancement de Gnuplot." << endl;
};


void cloud_particle::afficher_graphique(){
    afficher_graphique(energie_cinetique,"Energie cinetique");
    afficher_graphique(energie_potentielle, "Energie potentielle");
    afficher_graphique(energie_potentielle+energie_cinetique, "Energie totale");
    afficher_graphique(RayonRMS, "Rayon RMS");
};


double cloud_particle::d_max(){return sqrt(dist2_max);}
double cloud_particle::d_mean(){return dist_mean/cloud.size();}


particule& cloud_particle::operator[](int i){
    return cloud[i];
};


void cloud_particle::affiche(const std::string& name){
    // Initialisation du visualiseur : une seule fois
    if(!vis_initialisee){
        if(!vis.CreateVisualizerWindow("Nuage de points 3D", 1000, 800)){
            cerr << "Erreur de création de la fenêtre." << endl;
            return;
        }
        // Création du nuage
        point_cloud = make_shared<open3d::geometry::PointCloud>();
        for(int i = 0; i < cloud.size(); i++){
            point_cloud->points_.push_back(Eigen::Vector3d(cloud[i].x(),cloud[i].y(),cloud[i].z()));
        }
        point_cloud->PaintUniformColor({1.0,0.0,0.0});
        // Création du repère
        axes = open3d::geometry::TriangleMesh::CreateCoordinateFrame(1.0, Eigen::Vector3d(0,0,0));
        // Ajout des géométries UNE SEULE FOIS
        vis.AddGeometry(point_cloud);
        vis.AddGeometry(axes, false);
        /*
        // Configuration de la caméra
        auto& camera = vis.GetViewControl();
        camera.SetLookat(Eigen::Vector3d(0,0,0));
        camera.SetFront(Eigen::Vector3d(1,1,1).normalized());
        camera.SetUp(Eigen::Vector3d(0,0,1));
        camera.SetZoom(0.5);
        */
        vis.GetRenderOption().point_size_ = 4.0;
        vis_initialisee = true;
    }

    else{
        // Mise à jour des positions du nuage existant
        point_cloud->points_.resize(cloud.size());
        for(int i = 0; i < cloud.size(); i++)
            point_cloud->points_[i] = Eigen::Vector3d(cloud[i].x(),cloud[i].y(),cloud[i].z());
        // Information du visualiseur que la géométrie a changé
        vis.UpdateGeometry(point_cloud);
    }

    // Actualisation du rendu
    if(!vis.PollEvents())
        return;
    vis.UpdateRender();

    // Enregistrement de l'image
    if(!name.empty()){
        vis.CaptureScreenImage(name, true);
        cout << "Image sauvegardée : " << name << endl;
    }
}


int cloud_particle::size(){return cloud.size();};

double cloud_particle::t(){return time;};

