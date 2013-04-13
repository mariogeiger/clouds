#ifndef __MOUNTSIMPlE_HH__
#define __MOUNTSIMPLE_HH__

#include "mount.hh"

class MountSimple : public Mount
{
public:
	MountSimple(double xCenter, double yCenter, double amplitude, double xSpreads, double ySpreads); 
	double alt(double x, double y) const override;
	MountSimple* copy() const override;
	MountSimple* move() override;
	
private:
	double _xCenter;
	double _yCenter;
	double _amplitude;
	double _xSpreads2;
	double _ySpreads2;
};

#endif

