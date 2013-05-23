#ifndef __POTENTIAL__
#define __POTENTIAL__

#include "array3d.hh"
#include "vec2.hh"
#include "vec3.hh"
#include "mount.hh"
#include "worldcube.hh"

class Potential {
	public :
		Vec2 potential() const;
		Vec2 laplacian() const;
		
		void potential(const Vec2& other);
		void laplacian(const Vec2& other);
	private :
		Vec2 _potential;
		Vec2 _laplacian;
};

class PotentialField : public WorldCube<Potential>, public TextDrawable {
	public:
		PotentialField(size_t nx, size_t ny, size_t nz, double lambda);
		PotentialField operator=(const PotentialField&) = delete;
		PotentialField(const PotentialField&) = delete;
		
		void init(const double v, const Mount* mountain);
		
		void aff_potential() const;
		void aff_laplacian() const;
		
		void solve(const double epsilon, const double precision, const int max_iter, const Mount* mountain, const bool verbal);
		Vec3d wind_speed(const size_t i, const size_t j, const size_t k) const ;
		
		void aff_all(std::ostream& out) const;
		
		void calculate_laplacian(const Mount* mountain);
		
		void draw(std::ostream& out) const override;
		
	private:
		double _v;
		
		Vec2 finite_diff(const size_t i, const size_t j, const size_t k) const;
		double error() const;
		void iteration(const double epsilon, const Mount* mountain);
};
#endif
