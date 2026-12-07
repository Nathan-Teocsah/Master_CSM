#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include "particule.h"
using namespace std;

/*======== VECTEUR ===========*/
vect::vect(const int n,const double d):v(vector<double>(n,d)){};
vect::vect(const int n):v(vector<double>(n)){};
vect::vect(const vect& v):v(v.v){};
vect::vect(const vector& v):v(v){};

vect vect::operator+(const vect& v1) const{
    if (v1.size()!=v.size())
        throw "addition de vecteur de taille différente";
    int N = v.size();
    vect result(N);
    for (int i=0;i<N;i++)
        result[i] = v[i]+v1[i];
    return result;
};
vect vect::operator-(const vect& v1) const{
    if (v1.size()!=v.size())
        throw "soustraction de vecteur de taille différente";
    int N = v.size();
    vect result(N);
    for (int i=0;i<N;i++)
        result[i] = v[i]-v1[i];
    return result;
};
vect vect::operator*(const double lambda) const{
    int N = v.size();
    vect result(N);
    for (int i=0;i<N;i++)
        result[i] = lambda*v[i];
    return result;    
};
vect operator*(const double lambda, const vect& v){
    return v*lambda;
};
vect vect::operator/(const double lambda) const{
    int N = v.size();
    vect result(N);
    for (int i=0;i<N;i++)
        result[i] = v[i]/lambda;
    return result;    
};

vect vect::operator+=(const vect& v1){
    (*this) = (*this)+v1;
    return *(this);    
};

vect vect::operator/=(const double lambda){
    (*this) = (*this)/lambda;
    return *(this);    
};

double vect::norm() const{
    double Norm = 0;
    int N = v.size();
    for (int i=0;i<N;i++)
        Norm += v[i]*v[i];
    return sqrt(Norm);
};

/*======== PARTICULE ==========*/
particule::particule():dim(3),r_p(vect(dim,0.0)),v_p(vect(dim,0.0)),a_p(vect(dim,0.0)),M(0){};
particule::particule(const vect& r, const vect& v, const vect& a, const double m, const int dim):r_p(r),v_p(v),a_p(a), M(m), dim(dim){};
particule::particule(const particule& part):r_p(part.r),v_p(part.v),a_p(part.a),M(part.M),dim(part.dim){};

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

vect particule::plus(const particule& p,const string& cas) const{
    vect v,v1;
    if (cas=="r"){
        v = r_p;
        v1 = p.r_p;
    }
    if (cas=="v"){
        v = v_p;
        v1 = p.v_p;
    }
    if (cas=="a"){
        v = a_p;
        v1 = p.a_p;
    }
    return v+v1;
};

vect particule::moins(const particule& p,const string& cas) const{
    vect v,v1;
    if (cas=="r"){
        v = r_p;
        v1 = p.r_p;
    }
    if (cas=="v"){
        v = v_p;
        v1 = p.v_p;
    }
    if (cas=="a"){
        v = a_p;
        v1 = p.a_p;
    }
    
    return v-v1;
};


vect& particule::r(){return r_p;};
vect& particule::v(){return v_p;};
vect& particule::a(){return a_p;};

/*======== CLOUD ==========*/
cloud_particle::cloud_particle():cloud(vector<particule>(1)),
                                force(vector<vector<vect>>(0)),
                                time(0), R(1), M_total(1),
                                energie_cinetique(vect(0)),
                                energie_potentielle(vect(0)),
                                force_computed(vector<vector<bool>>(0)){};

cloud_particle::cloud_particle(const int N, const double R, const double M_total):cloud(vector<particule>(N)),
                                            force(vector<vector<vect>>(N)),
                                            time(0),R(R),M_total(M_total),
                                            energie_cinetique(vect(0)),
                                            energie_potentielle(vect(0)),
                                            force_computed(vector<vector<bool>>(N)){
    for (int i=0;i<N;i++){
        force[i] = vector<vect>(i+1,vect(3,0.0));
        force_computed[i] = vector<bool>(i+1,false);
    }

    // Générateur aléatoire
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<double> U(0.0, 1.0);
    uniform_real_distribution<double> V(-1.0, 1.0);

    for (int i = 0; i < N; i++) {
        cloud[i].m() = 1/N;

        double r = R * cbrt(U(gen));
        double phi = 2.0 * M_PI * U(gen);
        double cos_theta = V(gen);

        double sin_theta = sqrt(1.0 - cos_theta*cos_theta);
        cloud[i].x() = r * sin_theta * cos(phi);
        cloud[i].y() = r * sin_theta * sin(phi);
        cloud[i].z() = r * cos_theta;
    }
};


void cloud_particle::Compute_Force(const int I, const int J){
    int N = force.size();
    if (force_computed[I][J])
        return;
    const double epsilon_carre = epsilon*epsilon;
    const auto& dist = cloud[I].moins(cloud[J]);
    double norme = dist.norm();
    force[I][J] = G*cloud[I].m()*cloud[J].m()*dist/pow(norme*norme+epsilon_carre,1.5);
    force_computed[I][J] = true;
};

void cloud_particle::Compute_acceleration(){
    int N = cloud.size();
    for (int i=0;i<N;i++){
        for (int j=0;j<i;j++){
            cloud[i].a() += force[i][j];
        }
        for (int j=i+1;j<N;j++){
            cloud[i].a() += force[j][i];
        }
        cloud[i].a() /= cloud[i].m();
    }
};

void cloud_particle::reset_force(){
    int N = force.size();
    for (int i=0;i<N;i++)
        force_computed[i] = vector<bool>(i+1,false);
};

void cloud_particle::Compute_cinetic(){
    int N = cloud.size();
    double cin=0;
    for (int i=0;i<N;i++){
        cin += 0.5*cloud[i].m()*cloud[i].v().norm()*cloud[i].v().norm();
    }
    energie_cinetique.push_back(cin);
};

void cloud_particle::Compute_potentiel(){
    int N = cloud.size();
    double cpot=0;
    double epsilon_carre = epsilon*epsilon;
    for (int i=0;i<N;i++)
        for (int j=0;j<i;j++){
            double coef = pow((cloud[i]-cloud[j]).norm(),2);
            cpot += cloud[i].m()*cloud[j].m()*G/sqrt(coef+epsilon_carre);
        }
    energie_potentielle.push_back(cpot);
};

void cloud_particle::Update(){

}; 

