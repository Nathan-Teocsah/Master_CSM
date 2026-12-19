#include <iostream>
#include <vector>
#include <math.h>
#include <fstream>
#include "TFourier.h"
using namespace std;


/*=========== Classe COMPLEXE_ERROR =========*/
const char* Complexe_error::what() const{
    // 0 : division par 0
    if (cas==0)
        return "Division par 0 !";
    return "Exception non géré";
};

/*=========== Classe COMPLEXE ===========*/

/*----- constructeur ------*/
Complexe::Complexe():re(0),im(0){};
Complexe::Complexe(const double re, const double im):re(re),im(im){};
Complexe::Complexe(const Complexe& z):re(z.re),im(z.im){};

/*---- accesseur ----*/
double Complexe::real() const{return re;};
double Complexe::imag() const{return im;};
void Complexe::affiche() const{cout << re <<"+i"<<im<<endl;};

/*---- conjugué ----*/
Complexe Complexe::conjugate() const{return Complexe(re,-im);};
Complexe Complexe::exp() const{
    double norme = std::exp(re);

    return Complexe(norme*std::cos(im),norme*std::sin(im));
};

/*--- surcharge d'opérateur ----*/
Complexe Complexe::operator+(const Complexe& z) const{
    return Complexe(z.re+re,z.im+im);
};

Complexe Complexe::operator-(const Complexe& z) const{
    return Complexe(re-z.re,im-z.im);
};

Complexe Complexe::operator*(const Complexe& z) const{
    return Complexe(re*z.re-im*z.im,re*z.im+im*z.re);
};

Complexe Complexe::operator/(const Complexe& z) const{
    if (z==0){//On throw une erreur lorsque l'on divise par 0
        throw Complexe_error();
    }
    double norme2 = z.re*z.re + z.im*z.im;
    double a = re * z.re - im * z.im;
    double b = im * z.re - z.im * re;
    return Complexe(a/norme2,b/norme2);
};

Complexe& Complexe::operator+=(const Complexe& z){
    re +=z.re;
    im += z.im;
    return *this;
};
Complexe& Complexe::operator-=(const Complexe& z){
    re -=z.re;
    im -= z.im;
    return *this;
};
Complexe& Complexe::operator*=(const Complexe& z){
    re *=z.re;
    im *= z.im;
    return *this;
};
Complexe& Complexe::operator/=(const Complexe& z){
    if (z==0){//On throw une erreur lorsque l'on divise par 0
        throw Complexe_error();
    }
    double norme2 = z.re*z.re + z.im*z.im;
    re = (re * z.re - im * z.im)/norme2;
    im = (im * z.re - z.im * re)/norme2;
    return *this;
};
bool Complexe::operator==(const Complexe& z) const{
    if (re==z.re && im==z.im) return true;
    return false;
};
bool Complexe::operator!=(const Complexe& z) const{
    if (re!=z.re || im!=z.im) return true;
    return false;
};


/*============ CLASSE TFOURIER ============*/

FTVector::FTVector():f(nullptr),poly(vector<Complexe>(0)){};

FTVector::FTVector(int n):f(nullptr),poly(vector<Complexe>(n,0)){};

FTVector::FTVector(Complexe (*f)(double),int n):f(f){
    if (n==0)
        poly = vector<Complexe>(0);
    else
        for (int i=0;i<n;i++)
            poly.push_back(f((double) i/n));
};

FTVector::FTVector(const vector<Complexe>& poly):f(nullptr),poly(poly){};  
FTVector::FTVector(const FTVector& V):f(V.f){
    if (f==nullptr)
        poly = V.poly;
    else
        poly = vector<Complexe>(0);
}; 


FTVector::~FTVector(){
    poly.clear();
};


void FTVector::Initialize(int& n){
    if (poly.size()!=0)
        n = poly.size();
    else if (n!=0 && f!=nullptr){
        poly = vector<Complexe>(n);
        for (int i=0;i<n;i++)
            poly[i] = f((double) i/n)/n;            
    }
    else{
        cout << "Information manquante pour appliquer la transformee de fourier discrete." << endl;
        return;
    }
};

void FTVector::DiscreteFourier(int n){
    (*this).FTVector::Initialize(n);
    vector<Complexe> poly_transforme(n);
    for (int i = 0; i<n;i++)
        for (int j=0;j<n;j++){
            Complexe coef(0,-2*M_PI*i*j/n);
            poly_transforme[i] += poly[j]*coef.exp();
        }
    poly = poly_transforme;
};

void FTVector::DiscreteFourierInverse(){
    if (poly.size()==0){
        cout << "Il faut d'abord fournir le vecteur d'un signal" << endl;
        return;
    }

    int n = poly.size();
    vector<Complexe> poly_transforme(n);
    for (int i = 0; i<n;i++)
        for (int j=0;j<n;j++){
            Complexe coef(0,2*M_PI*i*j/n);
            poly_transforme[i] += poly[j]*coef.exp()/n;
        }
    poly = poly_transforme;
};

FTVector& FTVector::operator=(const FTVector& V){
    poly = V.poly;
    return *this;
};

Complexe& FTVector::operator[](const int i){
    return poly[i];
};

int FTVector::size(){
    return poly.size();
}

void FTVector::FastFourier(int fin, int debut, int iter, vector<Complexe>* p_poly){
    if (iter==1)  
        (*this).FTVector::Initialize(fin);

    if (fin==1){
        (*p_poly).push_back(poly[debut]);
        return;
    }

    int Ns2 = int(fin/2);
    vector<Complexe> pair,impair;

    (*this).FastFourier(Ns2, debut, 2*iter, &pair);
    (*this).FastFourier(Ns2, debut+iter, 2*iter, &impair);
    if (iter!=1){
        *p_poly = vector<Complexe>(fin);
        for (int k=0;k<Ns2;k++){
            Complexe p = pair[k];
            Complexe q = Complexe(0,-2*M_PI*k/fin).exp()*impair[k];
            (*p_poly)[k] = p+q;
            (*p_poly)[k+Ns2] = p-q;
        }    
    }
    else
        for (int k=0;k<Ns2;k++){
            Complexe p = pair[k];
            Complexe q(0,-2*M_PI*k/fin);
            q*=impair[k];
            poly[k] = p+q;
            poly[k+Ns2] = p-q;
        } 
};

void FTVector::Fourier(int n,const string cas){
    if (poly.size()!=0){
        if (n>poly.size())
            poly.resize(n);
        n = poly.size();
    }

    if (cas==""){
        if (pow(2,int(log2(n)))==n)
            FTVector::FastFourier(n);
        else
            FTVector::DiscreteFourier(n);
    }
    else if(cas=="fast"){
        if (pow(2,int(log2(n)))!=n){
            cout << "--> Utilisation de l'algorithme de Fourier discret (" << n<<" n'est pas une puissance de 2)"<<endl;
            FTVector::DiscreteFourier(n);
        }
        else
            FTVector::FastFourier(n);
    }
    else if(cas=="complete"){
        if (pow(2,int(log2(n)))!=n){
            int new_n = pow(2,int(log2(n))+1);
            cout << "--> Rajout de "<< new_n-n << "zeros à la fin du vecteur fourni." <<endl;
            for (int i=0;i<new_n-n;i++)
                poly.push_back(0);
            FTVector::DiscreteFourier(n);
        }
        else
            FTVector::FastFourier(n);
    }
    else if (cas=="discrete"){
        FTVector::DiscreteFourier(n);
    }
};


void FTVector::Fourier(const std::string cas){
    FTVector::Fourier(0,cas);
};

void FTVector::FourierInverse(){
    FTVector::DiscreteFourierInverse();
};

void FTVector::save(const std::string filename) const{
    if (poly.size()==0){
        cout << "il faut fournir un signal à enregistrer" <<endl;
    }
    ofstream fic(filename, ios::out);
    fic << poly.size() << endl;
    for (int i=0; i<poly.size();i++)
        fic << poly[i].real() << "+i"<<poly[i].imag() << endl;
};


/*=============== POLYNOME ===========*/

Polynome::Polynome(FTVector& V):FTVector(V){};
Polynome::Polynome(const int n):FTVector(n){};

Polynome Polynome::prodNaif(const& Polynome P)const{
    int N = (P.size()>(*this).size())?P.size():(*this).size();
    Polynome result(N);
    for (int i=0;i<N;i++)
        for (int j=0;j<=i;j++){
            Complexe p = (j<P.size())?P[j]:0;
            Complexe q = (N-1-j<(*this).size())?(*this)[N-1-j]:0;
            result[i]+=p*q;
        }
    return result;
};

Polynome Polynome::operator*(const& Polynome p)const{
    Polynome P(p);
    Polynome Q((*this));
    int N = (P.size()>Q.size())?P.size():Q.size();
    Polynome result(N);
    P.Fourier(N,"complete");
    Q.Fourier(N,"complete");
    for (int i=0;i<N;i++){
        result[i] = N*
    }
};