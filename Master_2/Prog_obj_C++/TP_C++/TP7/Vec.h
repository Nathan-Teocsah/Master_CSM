#ifndef H_VEC
#define H_VEC


#include <vector>
#include <iostream>

template <class T>
class Vec:public std::vector<T>{
    public :
        Vec(const int n):std::vector<T>(n){};
        Vec(const int n, const T x):std::vector<T>(n,x){};
        void init(const T x){
            int n = (*this).size();
            for (int i=0;i<n;i++)
                (*this)[i] = x;
        };
        void affiche() const{
            std::cout << "Vec = [";
            int n = (*this).size();
            for (int i=0;i<n;i++){
                std::cout << (*this)[i] ;
                if (i < n-1)
                    std::cout << ", ";
                else
                    std::cout << "]" <<std::endl;
            }
        };
        Vec operator+(const Vec& V) const{
            int a=V.size();
            int b=(*this).size();
            int c = (a>=b)?a:b;
            Vec X(c);
            for (int i=0;i<c;i++){
                if (i>= a)
                    X[i] = (*this)[i];
                else if(i>=b)
                    X[i] = V[i];
                else
                    X[i] = (*this)[i]+V[i];
            }
            return X;
        };
};

#endif