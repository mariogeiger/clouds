#include "mountsimple.hh"
#include <cmath>

MountSimple::MountSimple(double xCenter, double yCenter, double amplitude, double xSpreads, double ySpreads) :
	_xCenter(xCenter), _yCenter(yCenter), _amplitude(amplitude), _xSpreads2(2.0*xSpreads*xSpreads), _ySpreads2(2.0*ySpreads*ySpreads)
{
}

double MountSimple::alt(double x, double y) const
{
	double a = _amplitude * std::exp(-(x-_xCenter)*(x-_xCenter) / _xSpreads2 - (y-_yCenter)*(y-_yCenter) / _ySpreads2);
	return a < 0.5 ? 0.0 : a;
}

MountSimple* MountSimple::copy() const
{
	return new MountSimple(*this);
}

MountSimple* MountSimple::move() 
{
	return new MountSimple(std::move(*this));
}		
