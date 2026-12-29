#ifndef CLOUD
#define CLOUD

#include <vector>
#include <string>
#include <array>
#include "../particule/particule.h"


class cloud_particle:public particule{
    private:
        std::vector<double> ens_particule; // vecteur de taille nb_particule*10
        std::vector<particule> cloud; // Ensemble des particules au temps t=time
        std::vector<std::vector<vect3>> force; // Forces appliquées à chaque particules 
        double R; // rayon de la sphère dans laquelle évolue les particules
        double time; // temps courant
        double dt; // pas de temps
        double M_total; // masse totale du nuage
        double dist2_max=0.0;
        double dist_mean=0.0;
        vect energie_cinetique;
        vect energie_potentielle;
        vect RayonRMS;
        vect cinetic_moment;
        vect movement_quantity;
        vect3 cinetic_mom0, mov_quant0;
        std::vector<std::vector<bool>> force_computed;
        
        double epsilon; // constante de lissage
        const double G=1; // constante de gravitation : 6.6743e-11
        void Compute_Force(const int,const int);
        void Compute_acceleration(int i=-1);
        void Compute_cinetic();
        void Compute_potentiel();
        void reset_force();
        void invariant_vector();
        void save(const vect&,const std::string&);
    public:
        cloud_particle(); //  par défaut créé une particule à la position (0,0,0)
        cloud_particle(const int, const double, const double, const double R=1, const double M=1); // créé N particule uniformément dans une sphère de rayon R
        
        cloud_particle(const cloud_particle&) = delete;
        cloud_particle& operator=(const cloud_particle&) = delete;

        void update(); // update la position des particules
        double d_max();
        double d_mean();
        void affiche_terminal();
        int size();
        double t();
        double rayon_rms();
        void save();

        particule& operator[](int);
};

#endif