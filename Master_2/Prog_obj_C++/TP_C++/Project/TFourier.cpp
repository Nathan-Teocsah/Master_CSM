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

Complexe Complexe::operator/(const Complexe& z) const {
    if (z == Complexe(0))
        throw Complexe_error();

    double norme2 = z.re*z.re + z.im*z.im;
    double a = (re*z.re + im*z.im) / norme2;
    double b = (im*z.re - re*z.im) / norme2;
    return Complexe(a,b);
}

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
Complexe& Complexe::operator*=(const Complexe& z) {
    double a = re*z.re - im*z.im;
    double b = re*z.im + im*z.re;
    re = a;
    im = b;
    return *this;
};
Complexe& Complexe::operator/=(const Complexe& z) {
    double norme2 = z.re*z.re + z.im*z.im;
    double a = (re*z.re + im*z.im) / norme2;
    double b = (im*z.re - re*z.im) / norme2;
    re = a;
    im = b;
    return *this;
}
bool Complexe::operator==(const Complexe& z) const{
    if (re==z.re && im==z.im) return true;
    return false;
};
bool Complexe::operator!=(const Complexe& z) const{
    if (re!=z.re || im!=z.im) return true;
    return false;
};


/*============ CLASSE TFOURIER ============*/

FTVector::FTVector():f(nullptr),vector<Complexe>(0){};

FTVector::FTVector(int n):f(nullptr),vector<Complexe>(n,0){};

FTVector::FTVector(Complexe (*f)(double),int n):f(f),vector<Complexe>(n){
    for (int i=0;i<n;i++)
        (*this)[i] = f((double) i/n);
};

FTVector::FTVector(const vector<Complexe>& poly):f(nullptr),vector<Complexe>(poly){};  


void FTVector::Initialize(int& n){
    if ((*this).size()!=0)
        n = (*this).size();
    else if (n!=0 && f!=nullptr){
        (*this) = vector<Complexe>(n);
        for (int i=0;i<n;i++)
            (*this)[i] = f((double) i/n)/n;            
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
            poly_transforme[i] += (*this)[j]*coef.exp();
        }
    (*this) = poly_transforme;
};

void FTVector::DiscreteFourierInverse(){
    if ((*this).size()==0){
        cout << "Il faut d'abord fournir le vecteur d'un signal" << endl;
        return;
    }

    int n = (*this).size();
    vector<Complexe> poly_transforme(n);
    for (int i = 0; i<n;i++)
        for (int j=0;j<n;j++){
            Complexe coef(0,2*M_PI*i*j/n);
            poly_transforme[i] += (*this)[j]*coef.exp()/n;
        }
    (*this) = poly_transforme;
};


void FTVector::FastFourier(int fin,int debut,int iter,vector<Complexe>* p_poly){
    if (iter == 1)
        FTVector::Initialize(fin);

    // Cas de base : vecteur de taille 1
    if (fin == 1){
        if (iter != 1)
            p_poly->push_back((*this)[debut]);
        return;
    }

    int Ns2 = fin / 2;

    vector<Complexe> pair, impair;
    // Transformees des indices pairs et impairs
    FastFourier(Ns2, debut, 2*iter, &pair);
    FastFourier(Ns2, debut+iter, 2*iter, &impair);

    if (iter != 1)
    {
        p_poly->resize(fin);

        for (int k = 0; k < Ns2; k++)
        {
            Complexe p = pair[k];
            Complexe q = Complexe(0, -2*M_PI*k/fin).exp()*impair[k];

            (*p_poly)[k] = p + q;
            (*p_poly)[k+Ns2] = p - q;
        }
    }
    else
        for (int k = 0; k < Ns2; k++)
        {
            Complexe p = pair[k];
            Complexe q = Complexe(0, -2*M_PI*k/fin).exp()*impair[k];

            (*this)[k] = p + q;
            (*this)[k+Ns2] = p - q;
        }
};


void FTVector::Fourier(int n,const string cas){
    if ((*this).size()!=0){
        if (n>(*this).size())
            (*this).resize(n);
        n = (*this).size();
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
            int old_n = n;
            n = pow(2,int(log2(n))+1);
            cout << "--> Rajout de "<< n-old_n << "zeros à la fin du vecteur fourni." <<endl;
            (*this).resize(n,Complexe());
        }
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
    if ((*this).size()==0){
        cout << "il faut fournir un signal à enregistrer" <<endl;
    }
    ofstream fic(filename, ios::out);
    fic << (*this).size() << endl;
    for (int i=0; i<(*this).size();i++)
        fic << (*this)[i].real() << "+i"<<(*this)[i].imag() << endl;
};


/*=============== POLYNOME ===========*/

Polynome::Polynome():FTVector(){};
Polynome::Polynome(FTVector& V):FTVector(V){};
Polynome::Polynome(const int n):FTVector(n){};


Polynome Polynome::prodNaif(const Polynome& P) const{
    if (size() == 0 || P.size() == 0)
        return Polynome();
    int N = size() + P.size() - 1;
    Polynome result(N);
    for (int i = 0; i < (int)size(); i++)
        for (int j = 0; j < (int)P.size(); j++)
            result[i+j] += (*this)[i] * P[j];
    return result;
};

Polynome Polynome::operator*(const Polynome& p) const {
    if (size() == 0 || p.size() == 0)
        return Polynome();
    // Nombre de coefficients maximum du produit
    int L = size() + p.size() - 1;
    // Copies des polynômes
    Polynome P(p);
    Polynome Q(*this);

    // Transformées de Fourier rapides forcées (completion pas des zéros)
    P.Fourier(L, "complete");
    Q.Fourier(L, "complete");
    int N = P.size();
    // Produit terme à terme
    Polynome result(N);
    for (int i = 0; i < N; i++)
        result[i] = P[i] * Q[i];

    // Transformée de Fourier inverse
    result.FourierInverse();
    // Conservation des coefficients utiles
    result.resize(L);
    return result;
}


Polynome prod2PolyFFT(Polynome P1,Polynome P2){
    return P1*P2;
};