#ifndef H_PARTICULE
#define H_PARTICULE

#include <vector>

class particule:public std::vector<double>{
    private:
        std::vector<double> r; // Positions
        std::vector<double> v; // Vitesses
        std::vector<double> a; // Accélérations
        int dim;
    public:
        particule();
        particule(const std::vector<double>&,const std::vector<double>&,const std::vector<double>&, const int dim=3);
        particule(const particule&);
};

class cloud_particle:public particule{
    private:
        std::vector<particule> cloud;
        double time=0;
    public:
        cloud_particle();
};

#endif