#ifndef __GROUND__
#define __GROUND__

#include <vector>
#include <string>
#include "worldcube.hh"
#include "mount.hh"
#include "sky.hh"
#include "textdrawable.hh"
#include "random.hh"
#include "vec3.hh"

class Ground;

class GroundCell {														// classe abstraite, terrain générique
	public:
		GroundCell(Ground* soil);
		virtual ~GroundCell();
		
		void set_vegetation(float vege);
		float get_vegetation() const { return _vegetation; }
		
		virtual void init_vegetation() = 0;
		virtual void evolve_vegetation(double nb_rain, size_t i, size_t j, double dt) = 0;
		virtual std::string type_name() const = 0;
		virtual Vec3d soil() const = 0;
	protected:
		float _vegetation;		// dans [0,1]
		Ground* _soil;
};
																		// les trois types différents de terrains (polymorphisme)
class RockyGround : public GroundCell {
	public:
		RockyGround(Ground* soil);
		
		void init_vegetation() override;
		void evolve_vegetation(double nb_rain, size_t i, size_t j, double dt) override;
		std::string type_name() const override { return "rocky"; }
		inline Vec3d soil() const override { return Vec3d(1.0, 0.0, 0.0); }
};
class AridGround : public GroundCell {
	public:
		AridGround(Ground* soil);
		
		void init_vegetation() override;
		void evolve_vegetation(double nb_rain, size_t i, size_t j, double dt) override;
		std::string type_name() const override { return "arid"; }
		inline Vec3d soil() const override { return Vec3d(0.0, 1.0, 0.0); }
};
class FertileGround : public GroundCell {
	public:
		FertileGround(Ground* soil);
		
		void init_vegetation() override;
		void evolve_vegetation(double nb_rain, size_t i, size_t j, double dt) override;
		std::string type_name() const override { return "fertile"; }
		inline Vec3d soil() const override { return Vec3d(0.0, 0.0, 1.0); }
};

class Ground : public WorldCube<GroundCell*>, public TextDrawable { //Used as 2D array only !
	public:
		Ground(size_t Nx, size_t Ny, double lambda);
		~Ground();
		
		void init(const Mount* mountain, double limit_alt);
		void evolve(Sky& sky, double dt);
		
		Vec3d soil(double i, double j) const;
		double vegetation(double i, double j) const;
		
		void draw(std::ostream& out) const;
		
	private:
		const GroundCell& at(size_t i, size_t j) const { return *WorldCube::at(i,j,0); }
};

#endif
