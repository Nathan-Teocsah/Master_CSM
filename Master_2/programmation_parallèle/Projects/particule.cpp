#include <iostream>
#include <vector>
#include "particule.h"
using namespace std;

particule::particule():r(vector<double>(3,0.0)),v(vector<double>(3,0.0)),a(vector<double>(3,0.0)){};
particule::particule(const std::vector<double>& r, const std::vector<double>& v, const std::vector<double>& a):r(r),v(v),a(a){};
particule::particule(const particule& part):r(part.r),v(part.v),a(part.a){};