#ifndef __GROUND__
#define __GROUND__

#include "worldcube.hh"
#include "sky.hh"
#include "mount.hh"
#include "textdrawable.hh"

class GroundCell {
	public:
		GroundCell();
		
		void set_vegetation(double vege);
		double get_vegetation() const { return _vegetation; }
		void set_type(int t);
		int get_type() const { return _type; }
		
	private:
		int _type; // in {1, 2, 3}; 1 means "rocky", 2 means "arid", 3 means "fertile".
		double _vegetation;
};

class Ground : public WorldCube<GroundCell>, public TextDrawable { //Used as 2D array only !
	public:
		Ground(size_t Nx, size_t Ny, double lambda);
		
		void draw(std::ostream& out) const;
		void init(const Mount* mountain, double limit_alt);
		void evolve(Sky& sky);
	private:	
};

#endif
