#ifndef H_PARTICULE
#define H_PARTICULE

#include <vector>
#include <array>
#include <open3d/Open3D.h>

class vect:public std::vector<double>{
    public:
        vect(const int n=0);
        vect(const int n,const double);
        vect(const vect&);
        vect(const vector&);

        vect operator+(const vect&) const;
        vect operator-(const vect&) const;
        vect operator*(const double) const;
        vect operator/(const double) const;
        vect& operator+=(const vect&);
        vect& operator-=(const vect&);
        vect& operator/=(const double);

        double norm() const;
        double norm2() const; // norme au carré
};

vect operator*(const double, const vect&);

class vect3:public std::array<double,3>{
    public:
        vect3();
        vect3(const double);
        vect3(const vect3&);
        vect3(const array<double,3>&);

        vect3 operator+(const vect3&) const;
        vect3 operator-(const vect3&) const;
        vect3 operator*(const double) const;
        vect3 operator/(const double) const;
        vect3& operator+=(const vect3&);
        vect3& operator-=(const vect3&);
        vect3& operator/=(const double);

        double norm() const;
        double norm2() const; // norme au carré
};

vect3 operator*(const double, const vect3&);

class particule:public vect3{
    protected:
        vect3 r_p; // Positions
        vect3 v_p; // Vitesses
        vect3 a_p; // Accélérations
        double M; // Masse
        int dim;
    public:
        particule();
        particule(const vect3&, const vect3&, const vect3&, const double, const int dim=3);
        particule(const particule&);

        double& m();

        double& x();
        double& y();
        double& z();

        double& vx();
        double& vy();
        double& vz();

        double& ax();
        double& ay();
        double& az();

        vect3& r();
        vect3& v();
        vect3& a();
};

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
        int size();
        double t();
        double rayon_rms();
        void afficher_graphique();

        particule& operator[](int);

};

#endif