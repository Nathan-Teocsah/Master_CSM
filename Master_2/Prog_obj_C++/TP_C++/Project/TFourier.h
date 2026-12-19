#ifndef H_TFOURIER
#define H_TFOURIER

#include <vector>

class Complexe_error{
    private :
        int cas=0;
    public :
        const char* what() const;
};

class Complexe{
    private:
        double re,im;
    public:
        Complexe();
        Complexe(const double,const double i=0);
        Complexe(const Complexe&);

        double real() const;
        double imag() const;
        void affiche() const;

        Complexe conjugate() const;
        Complexe exp() const;

        Complexe operator+(const Complexe&) const;
        Complexe operator-(const Complexe&) const;
        Complexe operator*(const Complexe&) const;
        Complexe operator/(const Complexe&) const;

        Complexe& operator+=(const Complexe&);
        Complexe& operator-=(const Complexe&);
        Complexe& operator*=(const Complexe&);
        Complexe& operator/=(const Complexe&);
        bool operator==(const Complexe&) const;
        bool operator!=(const Complexe&) const;
};


class FTVector:public std::vector<Complexe>{
    private:
        vector<Complexe> poly;
        Complexe (*f)(double); //fonction périodique (de période 1 par défaut), sur laquelle on va appliquer la transformée de fourier
    
        void Initialize(int&);
        void DiscreteFourier(int n=0);
        void DiscreteFourierInverse();
        void FastFourier(int fin=0, int debut = 0, int iter = 1,vector<Complexe>* tmp_poly = nullptr);

    public:
        FTVector(); // Vecteur vide
        FTVector(int); // Vecteur de taille donné
        FTVector(Complexe (*)(double), int n=0); //Affectation à une fonction pour effectuer la transformée de fourier
        FTVector(const vector<Complexe>&); //Vecteur sur lequel appliquer la transformée de fourier (inverse ou non)
        FTVector(const FTVector&);  //par copie

        ~FTVector();//destructeur        

        FTVector& operator=(const FTVector&);
        Complexe& operator[](const int);
        int size();

        void Fourier(const int n = 0, const std::string cas="");
        void Fourier(const std::string cas);
        void FourierInverse();

        void save(const std::string filename) const;
};




class Polynome:public FTVector{
    public:
        Polynome(FTVector&);
        Polynome(const int);

        Polynome prodNaif(const& Polynome) const;
        Polynome operator*(const& Polynome) const;
};

Polynome prod2PolyFFT(Polynome,Polynome);


#endif