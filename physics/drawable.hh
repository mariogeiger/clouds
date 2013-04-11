#ifndef __DRAWABLE_HH__
#define __DRAWABLE_HH__

#include <iostream>

class Drawable
{
public:
	virtual void draw(std::ostream& out) const = 0;
	
	friend std::ostream& operator<< (std::ostream& out, const Drawable& t)
	{
		t.draw(out);
		return out;
	}
};

#endif
