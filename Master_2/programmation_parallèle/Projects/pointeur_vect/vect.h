#ifndef H_VECT
#define H_VECT

#include <vector>
#include <array>

class vect:public std::vector<double>{
    public:
        vect(const int n=0);
        vect(const int n,const double);
        vect(const vect&);
        vect(const vector&);

        vect operator+(const vect&) const;
        vect operator-(const vect&) const;
        vect operator*(const double) const;
        vect operator/(const double) const;
        vect& operator+=(const vect&);
        vect& operator-=(const vect&);
        vect& operator/=(const double);

        double norm() const;
        double norm2() const; // norme au carré
};

vect operator*(const double, const vect&);

class vect3 {
private:
    double* p_vec;    // mémoire externe, ou buf
    double  buf[3];   // stockage propre (temporaires, force[i][j], v12...)

public:
    vect3();                    // vecteur nul, stockage propre
    explicit vect3(double);   // (d,d,d), stockage propre
    explicit vect3(double*);  // vue sur p[0..2]

    vect3(const vect3&);
    vect3& operator=(const vect3&);   // copie les valeurs
    ~vect3() = default;

    void bind(double* p) {p_vec = p;}   // rattache à une mémoire externe
    double*& data() {return p_vec;}
    double* data() const {return p_vec;}  
    void set(double);                   // Initialise les valeurs rattaché à ce vecteur;
    void set(double, double, double);

    double&       operator[](int n)       {return p_vec[n];}
    const double& operator[](int n) const {return p_vec[n];}

    vect3 operator+(const vect3&) const;
    vect3 operator-(const vect3&) const;
    vect3 operator*(double)       const;
    vect3 operator/(double)       const;
    vect3& operator+=(const vect3&);
    vect3& operator-=(const vect3&);
    vect3& operator*=(double);
    vect3& operator/=(double);

    double norm2() const;
    double norm() const;

    vect3 operator^(const vect3&) const;
};
vect3 operator*(double, const vect3& );

#endif