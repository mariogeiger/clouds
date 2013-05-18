#ifndef __GROUND__
#define __GROUND__

#include <vector>
#include <string>
#include "worldcube.hh"
#include "mount.hh"
#include "sky.hh"
#include "textdrawable.hh"
#include "random.hh"

class Ground;

class GroundCell {														// classe abstraite, terrain générique
	public:
		GroundCell(Ground* soil);
		
		void set_vegetation(float vege);
		float get_vegetation() const { return _vegetation; }
		
		virtual void init_vegetation() = 0;
		virtual void evolve_vegetation(double nb_rain, size_t i, size_t j) = 0;
		virtual std::string type_name() const = 0;
	protected:
		float _vegetation;		// dans [0,1]
		Ground* _soil;
};
																		// les trois types différents de terrains (polymorphisme)
class RockyGround : public GroundCell {
	public:
		RockyGround(Ground* soil);
		
		void init_vegetation() override;
		void evolve_vegetation(double nb_rain, size_t i, size_t j) override;
		std::string type_name() const override { return "rocky"; }
};
class AridGround : public GroundCell {
	public:
		AridGround(Ground* soil);
		
		void init_vegetation() override;
		void evolve_vegetation(double nb_rain, size_t i, size_t j) override;
		std::string type_name() const override { return "arid"; }
};
class FertileGround : public GroundCell {
	public:
		FertileGround(Ground* soil);
		
		void init_vegetation() override;
		void evolve_vegetation(double nb_rain, size_t i, size_t j) override;
		std::string type_name() const override { return "fertile"; }
};

class Ground : public WorldCube<GroundCell*>, public TextDrawable { //Used as 2D array only !
	public:
		Ground(size_t Nx, size_t Ny, double lambda);
		
		void init(const Mount* mountain, double limit_alt);
		void evolve(Sky& sky);
		
		GroundCell* at(size_t i, size_t j) const { return WorldCube::at(i,j,0); }
		
		void draw(std::ostream& out) const;
		
	private:
};

#endif
