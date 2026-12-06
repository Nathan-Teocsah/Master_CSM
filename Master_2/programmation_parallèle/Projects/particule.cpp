#include <iostream>
#include <vector>
#include "particule.h"
using namespace std;


/*======== PARTICULE ==========*/
particule::particule():dim(3),r(vector<double>(dim,0.0)),v(vector<double>(dim,0.0)),a(vector<double>(dim,0.0)),m(0){};
particule::particule(const vector<double>& r, const vector<double>& v, const vector<double>& a, const double m, const int dim):r(r),v(v),a(a), m(m), dim(dim){};
particule::particule(const particule& part):r(part.r),v(part.v),a(part.a),m(part.m),dim(part.dim){};


/*======== CLOUD ==========*/
cloud_particle::cloud_particle():cloud(vector<particule>(1)),
                                force(vector<vector<vector<double>>>(1,vector<vector<double>>(1,vector<double>(dim,0.0)))),
                                time(0){};
cloud_particle(int N):cloud(vector<particule>(n)),
                      force(vector<vector<vector<double>>>(n)),
                      time(0){};

