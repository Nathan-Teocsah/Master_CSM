#ifndef H_PARTICULE
#define H_PARTICULE

#include "../pointeur_vect/vect.h"

class particule:public vect3{
    protected:
        vect3 r_p; // Positions
        vect3 v_p; // Vitesses
        vect3 a_p; // Accélérations
        double* p_M; // Masse
        int dim;
    public:
        particule();
        particule(double[4]); // initialise particule avec un tableau contenant x,y,z et la masse m, les autre vect3 ne sont pas initialisés
        //particule(const particule&);

        void init(double*,bool only_pos=false); // le type bool indique si on initialise uniquement les positions ou toutes les caractéristiques d'une particule

        particule& operator=(const particule&);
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