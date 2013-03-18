#include "potential.hh"
using namespace std;

PotentialField::PotentialField(size_t nx, size_t ny, size_t nz, double lambda)
	: _field(nx, ny, nz), _lambda(lambda) {}
	
double PotentialField::x(size_t i) const {
	return i*_lambda;
}
double PotentialField::y(size_t j) const {
	return (j - (_field.sizey()-1)/2.0)*_lambda;
}
double PotentialField::z(size_t k) const {
	return k*_lambda;
}

Vec2 Potential::potential() const {
	return _potential;
}
Vec2 Potential::laplacian() const {
	return _laplacian;
}
void Potential::potential(const Vec2& other) {
	_potential = other;
}
void Potential::laplacian(const Vec2& other) {
	_laplacian = other;
}
	
void PotentialField::init(double v, const Mount& mountain) {
	for(size_t i(0); i<_field.sizex(); i++) {
		for(size_t j(0); j<_field.sizey(); j++) {
			for(size_t k(0); k<_field.sizez(); k++) {
				if(z(k) <= mountain.alt(x(i), y(j))) {
					_field(i,j,k).potential(Vec2(0.0, 0.0));
				} else {
					_field(i,j,k).potential(Vec2(-z(k)*v/2.0, y(j)*v/2.0));
				}
				_field(i,j,k).laplacian(Vec2(0.0, 0.0));
			}
		}
	}
	//! j'avais justement fait une méthode qui évite les triples for pas beau, voila comment j'aurais écris sa mais j'avoue c'est pas forcément mieux
	for (int h = 0; h < _field.size(); ++h) {
		size_t i, j, k;
		Potential& p = _field.at(h, i, j, k);
		if(z(k) <= mountain.alt(x(a), y(j)))
			p.potential(Vec2(0.0, 0.0));
		else
			p.potential(Vec2(-z(k)*v/2.0, y(j)*v/2.0));
		p.laplacian(Vec2(0.0, 0.0));
	}
}
void PotentialField::calculate_laplacian() {
	for(size_t i(0); i<_field.sizex(); i++) {
		for(size_t j(0); j<_field.sizey(); j++) {
			for(size_t k(0); k<_field.sizez(); k++) {
				if(i==0 || j==0 || k==0 || i==_field.sizex()-1 || j==_field.sizey()-1 || k==_field.sizez()-1) {
					_field(i,j,k).laplacian(Vec2(-z(k)*v/2.0, y(j)*v/2.0)); //? Ils disent d'initialiser avec les condidtions de bords, mais il faut v, or on devrait pas mettre d'argument à cette méthode ?
					//! si tu ne veux pas demander v a l'utilisateur, sauve le dans un attribut
					//! tu ne dois pas mettre la valeur de bord dans le laplacien, tu dois calculer le laplacien comme d'hab sauf que les element hors champ tu les remplace par les valeurs du bord
				} else {
					_field(i,j,k).laplacian(_field(i-1,j,k).potential() + _field(i,j-1,k).potential() + _field(i,j,k-1).potential() -6*_field(i,j,k).potential() + _field(i+1,j,k).potential() + _field(i,j+1,k).potential() + _field(i,j,k+1).potential());
				}
			}
		}
	}
}
