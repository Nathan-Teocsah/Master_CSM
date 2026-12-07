#ifndef H_PARTICULE
#define H_PARTICULE

#include <vector>
#include <array>

class vect:public std::vector<double>{
    private:
        std::vector<double> v;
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
    private:
        std::array<double,3> v;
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
        std::vector<std::vector<vect>> force; // Forces appliquées à chaque particules 
        double R; // rayon de la sphère dans laquelle évolue les particules
        double time; // temps courant
        double dt; // pas de temps
        double M_total; // masse totale du nuage
        vect energie_cinetique;
        vect energie_potentielle;
        std::vector<std::vector<bool>> force_computed;

        const double epsilon=0.01; // constante de lissage
        const double G=6.6743e11; // constant de gravitation
        void Compute_Force(const int,const int);
        vect3& Compute_acceleration(const int);
        void Compute_cinetic();
        void Compute_potentiel();
        void reset_force();
    public:
        cloud_particle(); //  par défaut créé une particule à la position (0,0,0)
        cloud_particle(const int, const double, const double R=1, const double M=1); // créé N particule uniformément dans une sphère de rayon R
        void Update(); // update la position des particules
};

#endif