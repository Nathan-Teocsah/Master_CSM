#include "particule.h"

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

