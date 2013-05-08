#ifndef __GROUND__
#define __GROUND__

#include <vector>
#include "worldcube.hh"
#include "sky.hh"
#include "mount.hh"
#include "textdrawable.hh"

class Plant {
	public:
		Plant(double x, double y) : _x(x), _y(y), _age(0.0) {}
		
		double x() const { return _x; }
		double y() const { return _y; }
		
		//replicate();
		//grow();
		//die();
		
	private:
		double _x;
		double _y;
		double _age;	//! [0,1]
		double _range;
};

class GroundCell {
	public:
		enum Types {rocky , arid, fertile};
		
		GroundCell();
		
		void set_vegetation(double vege);
		double get_vegetation() const { return _vegetation; }
		void set_type(Types t);
		Types get_type() const { return _type; }
		void plants_evolve();
		
	private:
		Types _type;
		double _vegetation;
		std::vector<Plant> _plants;
};

class Ground : public WorldCube<GroundCell>, public TextDrawable { //Used as 2D array only !
	public:
		Ground(size_t Nx, size_t Ny, double lambda);
		
		void draw(std::ostream& out) const;
		void init(const Mount* mountain, double limit_alt);
		void evolve(Sky& sky);
		
		const GroundCell& at(size_t i, size_t j) const { return WorldCube::at(i,j,0); }
	private:	
};

#endif
