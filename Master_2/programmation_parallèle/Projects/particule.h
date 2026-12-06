#ifndef H_PARTICULE
#define H_PARTICULE

#include <vector>

class particule:public std::vector<double>{
    protected:
        std::vector<double> r; // Positions
        std::vector<double> v; // Vitesses
        std::vector<double> a; // Accélérations
        double m; // Masse
        int dim;
    public:
        particule();
        particule(const std::vector<double>&,const std::vector<double>&,const std::vector<double>&, const double, const int dim=3);
        particule(const particule&);
};

class cloud_particle:public particule{
    private:
        std::vector<particule> cloud; // Ensemble des particules au temps t=time
        std::vector<std::vector<std::vector<double>>> force; // Forces appliquées à chaque particules 
        double time; // temps courant

        double epsilon=0.01; // constante de lissage
        void Compute_Force();
        void Compute_acceleration();
        void Update_particle(); // update la position des particules
    public:
        cloud_particle(); //  par défaut créé une particule à la position (0,0,0)
        cloud_particle(int); // créé N particule uniformément
};

#endif