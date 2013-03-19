#include <cmath>
#include "mount.hh"
using namespace std;

Mount::Mount(const double& x0, const double& y0, const double& H, const double& sigma_x, const double& sigma_y) : _x0(x0), _y0(y0), _H(H), _sigma_x(sigma_x), _sigma_y(sigma_y) {};

double Mount::alt(const double& x, const double& y) const {
	double result(_H*exp(-pow((x-_x0),2)/(2*pow(_sigma_x,2)) -pow((y-_y0),2)/(2*pow(_sigma_y,2))));
	if(result >=0.5)
		return result;
	else
		return 0;
}
