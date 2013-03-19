#ifndef __POTENTIAL__
#define __POTENTIAL__

#include "array3d.hh"
#include "vec2.hh"
#include "mount.hh"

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
		PotentialField() = delete;
		PotentialField operator=(const PotentialField&) const = delete;
		PotentialField(const PotentialField&) = delete;
		
		double x(size_t i) const;
		double y(size_t j) const;
		double z(size_t k) const;
		
		void init(double v, const Mount& mountain);
		void calculate_laplacian();
		
		void aff_potential() const;
		void aff_laplacian() const;
	
	private:
		double _lambda;
		Array3D<Potential> _field;
};
#endif
