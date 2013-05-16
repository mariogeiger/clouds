#ifndef __GROUND__
#define __GROUND__

#include <vector>
#include "worldcube.hh"
#include "mount.hh"
#include "textdrawable.hh"
#include <random>

class Ground;

class NormalDistribution {
	public:
		NormalDistribution(double m, double s);
		float run() const;
		
	private:
		std::default_random_engine _generator;
		std::normal_distribution<double> _dist;
};

class GroundType {						//Virtual class, from which the three types below inherit
	public:
		GroundType(double m, double s);
	
		float init_vegetation() const;
		virtual float evolve_vegetation(double curr_veg, double nb_rain, size_t i, size_t j) const = 0;
	private:
		NormalDistribution _normalDist;
		Ground* _ground;
};

class Rocky : public GroundType {
	public:
		Rocky(double m, double s) : GroundType(m,s) {}
		float evolve_vegetation(double curr_veg, double nb_rain, size_t i, size_t j) const override;
};
class Arid : public GroundType {
	public:
		Arid(double m, double s) : GroundType(m,s) {}
		float evolve_vegetation(double curr_veg, double nb_rain, size_t i, size_t j) const override;
};
class Fertile : public GroundType {
	public:
		Fertile(double m, double s) : GroundType(m,s) {}
		float evolve_vegetation(double curr_veg, double nb_rain, size_t i, size_t j) const override;
};

class GroundCell {
	public:
		GroundCell();
		void set_vegetation(float vege);
		float get_vegetation() const { return _vegetation; }
		
	private:
		GroundType* _type;		// polymorphism, see above 
		float _vegetation;		// in [0,1]
};

class Ground : public WorldCube<GroundCell>, public TextDrawable { //Used as 2D array only !
	public:
		Ground(size_t Nx, size_t Ny, double lambda);
		
		void init(const Mount* mountain, double limit_alt);
		
		const GroundCell& at(size_t i, size_t j) const { return WorldCube::at(i,j,0); }
		
		
		//!void draw(std::ostream& out) const;
		//!void init(const Mount* mountain, double limit_alt);
		//!void evolve(Sky& sky);
		
		
	private:
};

#endif
