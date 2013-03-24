#include "potential.hh"
#include <iostream>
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
				if(z(k) <= mountain.alt(i, j)) {
					_field(i,j,k).potential(Vec2(0.0, 0.0));
				} else {
					_field(i,j,k).potential(Vec2(-z(k)*v/2.0, y(j)*v/2.0));
				}
				_field(i,j,k).laplacian(Vec2(0.0, 0.0));
			}
		}
	}
}
void PotentialField::calculate_laplacian() {
	for(size_t i(1); i<_field.sizex()-1; i++) {
		for(size_t j(1); j<_field.sizey()-1; j++) {
			for(size_t k(1); k<_field.sizez()-1; k++) {
				//if(z(k) <= mountain.alt(i, j)) {
				//	_field(i,j,k).laplacian( Vec2(0.0, 0.0) );
				//} else {
					_field(i,j,k).laplacian(finite_diff(i,j,k));
				//}
			}
		}
	}
}
double PotentialField::error() const {
	double sum(0.0);
	for(size_t i(0); i<_field.sizex(); i++) {
		for(size_t j(0); j<_field.sizey(); j++) {
			for(size_t k(0); k<_field.sizez(); k++) {
				sum += _field(i,j,k).laplacian().square_norm();
			}
		}
	}
	return sum;
}
void PotentialField::iteration(const double epsilon) {
	for(size_t i(1); i<_field.sizex()-1; i++) {
		for(size_t j(1); j<_field.sizey()-1; j++) {
			for(size_t k(1); k<_field.sizez()-1; k++) {
				_field(i,j,k).potential(_field(i,j,k).potential() + epsilon*finite_diff(i,j,k));
			}
		}
	}
}
Vec2 PotentialField::finite_diff(const size_t i, const size_t j, const size_t k) const {
	return _field(i-1,j,k).potential() + _field(i,j-1,k).potential() + _field(i,j,k-1).potential() -6*_field(i,j,k).potential() + _field(i+1,j,k).potential() + _field(i,j+1,k).potential() + _field(i,j,k+1).potential();
}

void PotentialField::aff_potential() const {
	for(size_t i(0); i<_field.sizex(); i++) {
		for(size_t j(0); j<_field.sizey(); j++) {
			for(size_t k(0); k<_field.sizez(); k++) {
				cout << i << " " << j << " " << k << " " << _field(i,j,k).potential().x() << " " << _field(i,j,k).potential().y() << endl;
			}
			cout << endl;
		}
	}
}
void PotentialField::aff_laplacian() const {
	for(size_t i(0); i<_field.sizex(); i++) {
		for(size_t j(0); j<_field.sizey(); j++) {
			for(size_t k(0); k<_field.sizez(); k++) {
				cout << i << " " << j << " " << k << " " << _field(i,j,k).laplacian().x() << " " << _field(i,j,k).laplacian().y() << endl;
			}
			cout << endl;
		}
	}
}
