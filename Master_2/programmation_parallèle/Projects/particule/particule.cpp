#include "particule.h"

/*======== PARTICULE ==========*/
particule::particule():dim(3),r_p(vect3(0.0)),v_p(vect3(0.0)),a_p(vect3(0.0)),p_M(nullptr){};
particule::particule(double* pos):r_p(pos),p_M(pos+3),dim(3){};
//particule::particule(const particule& part):r_p(part.r_p),v_p(part.v_p)6,a_p(part.a_p),M(part.M),dim(part.dim){};

particule& particule::operator=(const particule& p) {
    r_p.bind(p.r_p.data());
    v_p.bind(p.v_p.data());
    a_p.bind(p.a_p.data());
    p_M = p.p_M;
    dim = p.dim;
    return *this;
}

void particule::init(double* part, bool only_pos){
    r_p.bind(part);
    p_M = part+3;
    if (!only_pos){
        v_p.bind(part+3);
        a_p.bind(part+6);
        p_M = part+9;
    }
}

double& particule::m(){return *p_M;};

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

