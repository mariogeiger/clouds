#ifndef __POTENTIAL__
#define __POTENTIAL__

#include "array3d.hh"
#include "vec2.hh"
#include "mount.hh"
#include <array>

class Potential {
	public :
		Vec2 potential() const;
		Vec2 laplacian() const;
		
		void potential(const Vec2& other);
		void laplacian(const Vec2& other);
	private :
		Vec2 _potential;
		Vec2 _laplacian;
	//! cette ligne donne l'acces aux attributs depuis la classe PotentialField (http://en.wikipedia.org/wiki/Friend_class) à toi de voir
	//friend class PotentialField;
};

class PotentialField {
	public:
		PotentialField(size_t nx, size_t ny, size_t nz, double lambda);
		PotentialField operator=(const PotentialField&) = delete;
		PotentialField(const PotentialField&) = delete;
		
		double x(size_t i) const;
		double y(size_t j) const;
		double z(size_t k) const;
		
		void init(const double v, const Mount& mountain);
		
		void aff_potential() const;
		void aff_laplacian() const;
		
		void solve(const double epsilon, const double precision, const int max_iter, const bool verbal, const Mount& mountain);
		std::array<double, 3> wind_speed(const size_t i, const size_t j, const size_t k) const ;
		
		void aff_all() const;
		
		void calculate_laplacian(const Mount& mountain);
		
	private:
		double _lambda;
		double _v;
		Array3D<Potential> _field;
		
		
		Vec2 finite_diff(const size_t i, const size_t j, const size_t k) const;
		double error() const;
		void iteration(const double epsilon);
};
#endif
