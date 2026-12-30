#ifndef PARALLEL_CLOUD
#define PARALLEL_CLOUD

#include <vector>
#include <string>
#include <array>
#include "../particule/particule.h"


class cloud_particle:public particule{
    private:
        int N_total;
        std::vector<double> ens_particule; // vecteur de taille nb_particule*10
        std::vector<particule> cloud; // Ensemble des particules au temps t=time
        std::vector<double> donnees_tampon; // vecteur qui contient les particules qui vont "voyager" d'un processus à l'autre
        std::vector<particule> cloud_tampon; // Ensemble des positions et masses des particules transmise dans le tampon (structuration de cloud_tampon)
        std::vector<double> vitesse_tampon; // vecteur qui contient les particules qui vont "voyager" d'un processus à l'autre
        
        double R; // rayon de la sphère dans laquelle évolue les particules
        double time; // temps courant
        double dt; // pas de temps
        double M_total; // masse totale du nuage
        vect energie_cinetique;
        vect energie_potentielle;
        vect cinetic_moment;
        vect movement_quantity;
        vect RayonRMS;
        
        int send_rang;
        int recv_mpi;
        int rang_mpi;
        int send_mpi;
        int num_tampon; // Numéro d'origine du tampon
        int taille_tampon;
        int P; //nombre de processeurs

        std::vector<vect3> v12; //vitesse au temps 1/2
        vect3 r_CM; // Centre de masse
        vect3 force; // Variable déclarée une fois pour éviter d'avoir à attribuer de la mémoire pour chaque calcu de force.
        vect3 mov_quant0, cinetic_mom0;
        vect err_R;
        vect err_E;
        double cpot; // nescessaire pour le calcul de l'énergie potentiel par l'algorithme en anneau
        double epsilon; // constante de lissage
        double epsilon_carre;
        const double G=1; // constant de gravitation : 6.6743e-11
        void Compute_Force(const int,const int);
        void Compute_tampon_acceleration();
        void Compute_tampon_potentiel();
        void Centre_mass_tampon();
        void compute_rayon_rms();
        void Algorithme_Anneau(std::vector<void (cloud_particle::*)()>);
        void Compute_cinetic();
        void save(const vect&,const std::string&);
        void invariant_vector();
    public:
        cloud_particle(int, const double, const double, const int rang_max = -1, const double R=1, const double M=1); // créé N particule uniformément dans une sphère de rayon R

        cloud_particle(const cloud_particle&) = delete;
        cloud_particle& operator=(const cloud_particle&) = delete;
        
        void send_cloud();
        void recv_cloud();
        void recv_r();
        void send_r();
        particule& operator[](int);
        void update(); // update la position des particules
        void affiche_terminal();
        int size();
        double t();
        double rayon_rms();
        void save(std::string cas = "all",int i =-1);
        double ecart_relatif(cloud_particle&);
};

#endif