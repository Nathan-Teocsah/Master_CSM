#include <iostream>
#include <vector>
#include <array>
#include <random>
#include <cmath>
#include "particule.h"
using namespace std;

/*======== VECTEUR ===========*/
vect::vect(const int n,const double d):v(vector<double>(n,d)){};
vect::vect(const int n):v(vector<double>(n)){};
vect::vect(const vect& v):v(v.v){};
vect::vect(const vector<double>& v):v(v){};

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

vect& vect::operator+=(const vect& v1){
    (*this) = (*this)+v1;
    return *(this);    
};


vect& vect::operator-=(const vect& v1){
    (*this) = (*this)-v1;
    return *(this);    
};

vect& vect::operator/=(const double lambda){
    (*this) = (*this)/lambda;
    return *(this);    
};


double vect::norm2() const{
    double Norm = 0;
    int N = v.size();
    for (int i=0;i<N;i++)
        Norm += v[i]*v[i];
    return Norm;
};

double vect::norm() const{
    return sqrt((*this).norm());
};

/*======== VECTEUR 3D ==========*/
vect3::vect3():v({0,0,0}){};
vect3::vect3(const double d):v({d,d,d}){};
vect3::vect3(const vect3& v):v(v.v){};
vect3::vect3(const array<double,3>& v):v(v){};

vect3 vect3::operator+(const vect3& v1) const{
    vect3 result;
    for (int i=0;i<3;i++)
        result[i] = v[i]+v1[i];
    return result;
};
vect3 vect3::operator-(const vect3& v1) const{
    vect3 result;
    for (int i=0;i<3;i++)
        result[i] = v[i]-v1[i];
    return result;
};
vect3 vect3::operator*(const double lambda) const{
    vect3 result;
    for (int i=0;i<3;i++)
        result[i] = {lambda*v[i];
    return result;    
};
vect3 operator*(const double lambda, const vect3& v){
    return v*lambda;
};
vect3 vect3::operator/(const double lambda) const{
    vect3 result;
    for (int i=0;i<3;i++)
        result[i] = v[i]/lambda;
    return result;    
};

vect3& vect3::operator+=(const vect3& v1){
    (*this) = (*this)+v1;
    return *(this);    
};


vect3& vect3::operator-=(const vect3& v1){
    (*this) = (*this)-v1;
    return *(this);    
};

vect3& vect3::operator/=(const double lambda){
    (*this) = (*this)/lambda;
    return *(this);    
};


double vect3::norm2() const{
    double Norm = 0;
    int N = v.size();
    for (int i=0;i<N;i++)
        Norm += v[i]*v[i];
    return Norm;
};

double vect3::norm() const{
    return sqrt((*this).norm());
};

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

/*======== CLOUD ==========*/
cloud_particle::cloud_particle():cloud(vector<particule>(1)),
                                force(vector<vector<vect>>(0)),
                                time(0), R(1), M_total(1), dt(0),
                                energie_cinetique(vect(0)),
                                energie_potentielle(vect(0)),
                                force_computed(vector<vector<bool>>(0)){};

cloud_particle::cloud_particle(const int N, const double dt, const double R, const double M_total):cloud(vector<particule>(N)),
                                            force(vector<vector<vect>>(N)),
                                            time(0),R(R),M_total(M_total),dt(dt),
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

    double masse = M_total/N;
    for (int i = 0; i < N; i++) {
        cloud[i].m() = masse;

        double r = R * cbrt(U(gen));
        double phi = 2.0 * M_PI * U(gen);
        double cos_theta = V(gen);

        double sin_theta = sqrt(1.0 - cos_theta*cos_theta);
        cloud[i].x() = r * sin_theta * cos(phi);
        cloud[i].y() = r * sin_theta * sin(phi);
        cloud[i].z() = r * cos_theta;
    }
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


void cloud_particle::Compute_Force(const int I, const int J){
    if (force_computed[I][J])
        return;
    const double epsilon_carre = epsilon*epsilon;
    const auto& dist = cloud[I].moins(cloud[J]);
    double norme = dist.norm();
    double r2 = norme*norme+epsilon_carre;
    double inv = 1/sqrt(r2);
    double inv3 = inv*inv*inv;
    force[I][J] = G*cloud[I].m()*cloud[J].m()*dist*inv3;
    force_computed[I][J] = true;
    
};

vect3& cloud_particle::Compute_acceleration(const int i){
    cloud[i].a() = vect3(0.0);
    int N = cloud.size();
    for (int j=0;j<i;j++){
        Compute_Force(i,j);
        cloud[i].a() += force[i][j];
    }
    for (int j=i+1;j<N;j++){
        Compute_Force(j,i);
        cloud[i].a() -= force[j][i];
    }
    cloud[i].a() /= cloud[i].m();
    return cloud[i].a();
};

void cloud_particle::reset_force(){
    int N = force.size();
    for (int i=0;i<N;i++)
        force_computed[i] = vector<bool>(i+1,false);
};

void cloud_particle::Update(){
    int N = cloud.size();
    for (int i=0;i<N;i++){
        vect3 v12 = cloud[i].v() + 0.5*dt*cloud[i].a();
        cloud[i].r() += dt*v12;
        cloud[i].v() = v12 + 0.5*dt*Compute_acceleration(i);
    }
    reset_force();
}; 

