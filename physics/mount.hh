#ifndef __MOUNT__
#define __MOUNT__

#include "drawable.hh"

class Mount : public TextDrawable
{
public :
	virtual double alt(double x, double y) const = 0;
	virtual Mount* copy() const = 0;
	virtual Mount* move() = 0;
	
	void draw(std::ostream& out) const override;
};

#endif
