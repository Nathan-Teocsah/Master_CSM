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
vect3::vect3() : p_vec(buf) { buf[0] = buf[1] = buf[2] = 0.; }
vect3::vect3(double d) : p_vec(buf) { buf[0] = buf[1] = buf[2] = d; }
vect3::vect3(double* p) : p_vec(p) {}

vect3::vect3(const vect3& v) {
    if (v.p_vec == v.buf){                 // v possède ses données : copie profonde
        for (int i = 0; i < 3; i++) buf[i] = v.buf[i];
        p_vec = buf;
    }
    else 
        p_vec = v.p_vec;                    // v est une vue : on reste une vue
}

vect3& vect3::operator=(const vect3& v) {
    for (int i = 0; i < 3; i++) p_vec[i] = v.p_vec[i];
    return *this;
}

void vect3::set(double d) { p_vec[0] = p_vec[1] = p_vec[2] = d; }
void vect3::set(double x, double y, double z) { p_vec[0] = x; p_vec[1] = y; p_vec[2] = z; }

vect3 vect3::operator+(const vect3& v) const { vect3 r; for (int i=0;i<3;i++) r[i] = p_vec[i]+v[i]; return r; }
vect3 vect3::operator-(const vect3& v) const { vect3 r; for (int i=0;i<3;i++) r[i] = p_vec[i]-v[i]; return r; }
vect3 vect3::operator*(double l) const       { vect3 r; for (int i=0;i<3;i++) r[i] = l*p_vec[i];    return r; }
vect3 vect3::operator/(double l) const       { vect3 r; for (int i=0;i<3;i++) r[i] = p_vec[i]/l;    return r; }
vect3 operator*(double l, const vect3& v)    { return v * l; }

vect3& vect3::operator+=(const vect3& v) { for (int i=0;i<3;i++) p_vec[i] += v[i]; return *this; }
vect3& vect3::operator-=(const vect3& v) { for (int i=0;i<3;i++) p_vec[i] -= v[i]; return *this; }
vect3& vect3::operator*=(double l)       { for (int i=0;i<3;i++) p_vec[i] *= l;    return *this; }
vect3& vect3::operator/=(double l)       { for (int i=0;i<3;i++) p_vec[i] /= l;    return *this; }

double vect3::norm2() const { return p_vec[0]*p_vec[0] + p_vec[1]*p_vec[1] + p_vec[2]*p_vec[2]; }
double vect3::norm() const  { return std::sqrt(norm2()); }

vect3 vect3::operator^(const vect3& v) const {
    vect3 r;
    r[0] = p_vec[1]*v.p_vec[2] - p_vec[2]*v.p_vec[1];
    r[1] = p_vec[2]*v.p_vec[0] - p_vec[0]*v.p_vec[2];
    r[2] = p_vec[0]*v.p_vec[1] - p_vec[1]*v.p_vec[0];
    return r;
}