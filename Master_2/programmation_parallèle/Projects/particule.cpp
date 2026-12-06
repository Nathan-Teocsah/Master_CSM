#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include "particule.h"
using namespace std;


/*======== PARTICULE ==========*/
particule::particule():dim(3),r(vector<double>(dim,0.0)),v(vector<double>(dim,0.0)),a(vector<double>(dim,0.0)),m(0){};
particule::particule(const vector<double>& r, const vector<double>& v, const vector<double>& a, const double m, const int dim):r(r),v(v),a(a), m(m), dim(dim){};
particule::particule(const particule& part):r(part.r),v(part.v),a(part.a),m(part.m),dim(part.dim){};

double particule::x(){return r[0];};
double particule::y(){return r[1];};
double particule::z(){return r[2];};

double particule::vx(){return v[0];};
double particule::vy(){return v[1];};
double particule::vz(){return v[2];};

double particule::ax(){return a[0];};
double particule::ay(){return a[1];};
double particule::az(){return a[2];};

/*======== CLOUD ==========*/
cloud_particle::cloud_particle():cloud(vector<particule>(1)),
                                force(vector<vector<vector<double>>>(1,vector<vector<double>>(1,vector<double>(dim,0.0)))),
                                time(0),
                                R(1){};
cloud_particle::cloud_particle(const int N, const double R):cloud(vector<particule>(N)),
                                            force(vector<vector<vector<double>>>(N)),
                                            time(0),
                                            R(R){
    for (int i=0;i<N;i++){
        force[i] = vector<vector<double>>(i+1,vector<double>(3,0.0));
    }

    // Générateur aléatoire
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<double> U(0.0, 1.0);
    uniform_real_distribution<double> V(-1.0, 1.0);

    for (int i = 0; i < N; i++) {

        double r = R * cbrt(U(gen));
        double phi = 2.0 * M_PI * U(gen);
        double cos_theta = V(gen);

        double sin_theta = sqrt(1.0 - cos_theta*cos_theta);
        cloud[i].x() = r * sin_theta * cos(phi);
        cloud[i].y() = r * sin_theta * sin(phi);
        cloud[i].z() = r * cos_theta;
    }
};

