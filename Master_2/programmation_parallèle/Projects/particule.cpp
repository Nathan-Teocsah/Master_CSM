#include <iostream>
#include <vector>
#include "particule.h"
using namespace std;

particule::particule():dim(3),r(vector<double>(dim,0.0)),v(vector<double>(dim,0.0)),a(vector<double>(dim,0.0)){};
particule::particule(const std::vector<double>& r, const std::vector<double>& v, const std::vector<double>& a, const int dim):r(r),v(v),a(a), dim(dim){};
particule::particule(const particule& part):r(part.r),v(part.v),a(part.a),dim(part.dim){};