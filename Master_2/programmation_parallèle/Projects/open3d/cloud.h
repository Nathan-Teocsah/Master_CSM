#ifndef CLOUD
#define CLOUD

#include <vector>
#include <array>
#include "../particule/particule.h"
#include "../vect/vect.h"
#include <open3d/Open3D.h>


class cloud_particle:public particule{
    private:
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
        std::vector<std::vector<bool>> force_computed;

        open3d::visualization::Visualizer vis;// Géométries conservées entre les images
        std::shared_ptr<open3d::geometry::PointCloud> point_cloud;
        std::shared_ptr<open3d::geometry::TriangleMesh> axes;
        bool vis_initialisee = false;
        
        const double epsilon=0.05; // constante de lissage
        const double G=1; // constant de gravitation : 6.6743e-11
        void Compute_Force(const int,const int);
        void Compute_acceleration(int i=-1);
        void Compute_cinetic();
        void Compute_potentiel();
        void reset_force();
        void afficher_graphique(const vect&,const std::string&);
    public:
        cloud_particle(); //  par défaut créé une particule à la position (0,0,0)
        cloud_particle(const int, const double, const double R=1, const double M=1); // créé N particule uniformément dans une sphère de rayon R
        
        void update(); // update la position des particules
        double d_max();
        double d_mean();
        void affiche(const std::string& save = "");
        void affiche_terminal();
        int size();
        double t();
        double rayon_rms();
        void afficher_graphique();

        particule& operator[](int);

};

#endif