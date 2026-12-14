#ifndef HEADER_H
#define HEADER_H
    #include <iostream>

    int prod(int,int);
    double prod(double,double);
    float carreV(float);
    void carreP(float*);
    void carreR(float&);

    class Point{
        private:
            float xP,yP;
        public:
            Point(float x=1,float y=2);
            void affiche();
            ~ Point(){ std::cout << " destruction d ' un point : " << this << std::endl ;}
    };
#endif