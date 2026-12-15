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

class vect3:public std::array<double,3>{
    public:
        vect3();
        vect3(const double);
        //vect3(const vect3&);
        //vect3(const array<double,3>&);

        vect3 operator+(const vect3&) const;
        vect3 operator-(const vect3&) const;
        vect3 operator*(const double) const;
        vect3 operator/(const double) const;
        vect3& operator+=(const vect3&);
        vect3& operator-=(const vect3&);
        vect3& operator/=(const double);

        double norm() const;
        double norm2() const; // norme au carré
};

vect3 operator*(const double, const vect3&);

#endif