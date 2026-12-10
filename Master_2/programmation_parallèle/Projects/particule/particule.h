#ifndef H_PARTICULE
#define H_PARTICULE

#include <vector>
#include "../vect/vect.h"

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

#endif