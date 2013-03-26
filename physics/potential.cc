#include "potential.hh"
#include <iostream>
using namespace std;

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

PotentialField::PotentialField(size_t nx, size_t ny, size_t nz, double lambda) : WorldCube<Potential>(nx, ny, nz, lambda), _v(0.0) {};
	
void PotentialField::init(const double v, const Mount& mountain) {
	_v = v;
	for(size_t i(0); i<_d.sizex(); i++) {
		for(size_t j(0); j<_d.sizey(); j++) {
			for(size_t k(0); k<_d.sizez(); k++) {
				if(kToZ(k) <= mountain.alt(iToX(i), jToY(j))) {
					_d(i,j,k).potential(Vec2(0.0, 0.0));
				} else {
					_d(i,j,k).potential(Vec2(-kToZ(k)*_v/2.0, jToY(j)*_v/2.0));
				}
				_d(i,j,k).laplacian(Vec2(0.0, 0.0));
			}
		}
	}
}
void PotentialField::calculate_laplacian(const Mount& mountain) {
	for(size_t i(1); i<_d.sizex()-1; i++) {
		for(size_t j(1); j<_d.sizey()-1; j++) {
			for(size_t k(1); k<_d.sizez()-1; k++) {
				if(kToZ(k) <= mountain.alt(iToX(i), jToY(j))) {
					_d(i,j,k).laplacian( Vec2(0.0, 0.0) );
				} else {
					_d(i,j,k).laplacian(finite_diff(i,j,k));
				}
			}
		}
	}
}
double PotentialField::error() const {
	double sum(0.0);
	for(size_t i(0); i<_d.sizex(); i++) {
		for(size_t j(0); j<_d.sizey(); j++) {
			for(size_t k(0); k<_d.sizez(); k++) {
				sum += _d(i,j,k).laplacian().square_norm();
			}
		}
	}
	return sum;
}
void PotentialField::iteration(const double epsilon, const Mount& mountain) {
	calculate_laplacian(mountain);
	for(size_t i(1); i<_d.sizex()-1; i++) {
		for(size_t j(1); j<_d.sizey()-1; j++) {
			for(size_t k(1); k<_d.sizez()-1; k++) {
				_d(i,j,k).potential(_d(i,j,k).potential() + epsilon*_d(i,j,k).laplacian());
			}
		}
	}
}
Vec2 PotentialField::finite_diff(const size_t i, const size_t j, const size_t k) const {
	return _d(i-1,j,k).potential() + _d(i,j-1,k).potential() + _d(i,j,k-1).potential() -6*_d(i,j,k).potential() + _d(i+1,j,k).potential() + _d(i,j+1,k).potential() + _d(i,j,k+1).potential();
}

void PotentialField::solve(const double epsilon, const double precision, const int max_iter, const bool verbal, const Mount& mountain) {
	int counter(1);
	do {
		iteration(epsilon, mountain);
		counter++;
		if(verbal) {
			cout << counter << " " << error() << endl;
			cout << counter << " : Potentiel" << endl << endl;
			aff_potential();
			cout << endl << counter << " : Laplacien" << endl << endl;
			aff_laplacian();
			cout << endl << endl;
		}
	} while(error() > precision && counter <= max_iter);
}

array<double, 3> PotentialField::wind_speed(const size_t i, const size_t j, const size_t k) const {
	array<double, 3> speed = {0.0, 0.0, 0.0};
	if(i==0 || j==0 || k==0 || i==_d.sizex()-1 || j==_d.sizey()-1 || k==_d.sizez()-1) {
		speed[0] = _v * iToX(i);
		speed[1] = _v * jToY(j);
		speed[2] = _v * kToZ(k);
	} else {
		speed[0] = (_d(i,j+1,k).potential().y()					//FAUX : CHANGER, ET UTILISER VECTEUR3D
				  - _d(i,j-1,k).potential().y()
				  - _d(i,j,k+1).potential().x()
				  + _d(i,j,k-1).potential().x())/(2.0*_lambda);
		speed[1] = (-_d(i+1,j,k).potential().y()
				  + _d(i-1,j,k).potential().y())/(2.0*_lambda);
		speed[2] = (_d(i+1,j,k).potential().x()
				  - _d(i-1,j,k).potential().x())/(2.0*_lambda);
	}
	return speed;
}

void PotentialField::aff_potential() const {
	for(size_t i(0); i<_d.sizex(); i++) {
		for(size_t j(0); j<_d.sizey(); j++) {
			for(size_t k(0); k<_d.sizez(); k++) {
				cout << i << " " << j << " " << k << " " << _d(i,j,k).potential().x() << " " << _d(i,j,k).potential().y() << endl;
			}
			cout << endl;
		}
	}
}
void PotentialField::aff_laplacian() const {
	for(size_t i(0); i<_d.sizex(); i++) {
		for(size_t j(0); j<_d.sizey(); j++) {
			for(size_t k(0); k<_d.sizez(); k++) {
				cout << i << " " << j << " " << k << " " << _d(i,j,k).laplacian().x() << " " << _d(i,j,k).laplacian().y() << endl;
			}
			cout << endl;
		}
	}
}

void PotentialField::aff_all() const {
	array<double, 3> speed = {0.0, 0.0, 0.0};
	for(size_t i(0); i<_d.sizex(); i++) {
		for(size_t j(0); j<_d.sizey(); j++) {
			for(size_t k(0); k<_d.sizez(); k++) {
				speed = wind_speed(i,j,k);
				cout << i << " " << j << " " << k << " "
					 <<_d(i,j,k).potential().x() << " " << _d(i,j,k).potential().y() << " "
					 << speed[0] << " " << speed[1] << " " << speed[2] << " "
					 << speed[0]*speed[0]+speed[1]*speed[1]+speed[2]*speed[2] << endl;
			}
			cout << endl;
		}
	}
}
