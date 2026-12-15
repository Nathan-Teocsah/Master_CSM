 #include "vect.h"
 #include <cmath>

/*======== VECTEUR ===========*/
vect::vect(const int n,const double d):vector<double>(n,d){};
vect::vect(const int n):vector<double>(n){};
vect::vect(const vect& v):vector<double>(v){};
vect::vect(const vector<double>& v):vector<double>(v){};

vect vect::operator+(const vect& v1) const{
    if (v1.size()!=(*this).size())
        throw "addition de vecteur de taille différente";
    int N = (*this).size();
    vect result(N);
    for (int i=0;i<N;i++)
        result[i] = (*this)[i]+v1[i];
    return result;
};
vect vect::operator-(const vect& v1) const{
    if (v1.size()!=(*this).size())
        throw "soustraction de vecteur de taille différente";
    int N = (*this).size();
    vect result(N);
    for (int i=0;i<N;i++)
        result[i] = (*this)[i]-v1[i];
    return result;
};
vect vect::operator*(const double lambda) const{
    int N = (*this).size();
    vect result(N);
    for (int i=0;i<N;i++)
        result[i] = lambda*(*this)[i];
    return result;    
};
vect operator*(const double lambda, const vect& v){
    return v*lambda;
};
vect vect::operator/(const double lambda) const{
    int N = (*this).size();
    vect result(N);
    for (int i=0;i<N;i++)
        result[i] = (*this)[i]/lambda;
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
    int N = (*this).size();
    for (int i=0;i<N;i++)
        Norm += (*this)[i]*(*this)[i];
    return Norm;
};

double vect::norm() const{
    return sqrt((*this).norm2());
};

/*======== VECTEUR 3D ==========*/
vect3::vect3():array<double,3>{0,0,0}{};
vect3::vect3(const double d):array<double,3>{d,d,d}{};
//vect3::vect3(const vect3& v):array<double,3>(v){};
//vect3::vect3(const array<double,3>& v):array<double,3>(v){};

vect3 vect3::operator+(const vect3& v1) const{
    vect3 result;
    for (int i=0;i<3;i++)
        result[i] = (*this)[i]+v1[i];
    return result;
};
vect3 vect3::operator-(const vect3& v1) const{
    vect3 result;
    for (int i=0;i<3;i++)
        result[i] = (*this)[i]-v1[i];
    return result;
};
vect3 vect3::operator*(const double lambda) const{
    vect3 result;
    for (int i=0;i<3;i++)
        result[i] = lambda*(*this)[i];
    return result;    
};
vect3 operator*(const double lambda, const vect3& v){
    return v*lambda;
};
vect3 vect3::operator/(const double lambda) const{
    vect3 result;
    for (int i=0;i<3;i++)
        result[i] = (*this)[i]/lambda;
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
    for (int i=0;i<3;i++)
        Norm += (*this)[i]*(*this)[i];
    return Norm;
};

double vect3::norm() const{
    return sqrt((*this).norm2());
};