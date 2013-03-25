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
	
void PotentialField::init(const double v, const Mount& mountain) {
	_v = v;
	for(size_t i(0); i<_field.sizex(); i++) {
		for(size_t j(0); j<_field.sizey(); j++) {
			for(size_t k(0); k<_field.sizez(); k++) {
				if(z(k) <= mountain.alt(x(i), y(j))) {
					_field(i,j,k).potential(Vec2(0.0, 0.0));
				} else {
					_field(i,j,k).potential(Vec2(-z(k)*_v/2.0, y(j)*_v/2.0));
				}
				_field(i,j,k).laplacian(Vec2(0.0, 0.0));
			}
		}
	}
}
void PotentialField::calculate_laplacian(const Mount& mountain) {
	for(size_t i(1); i<_field.sizex()-1; i++) {
		for(size_t j(1); j<_field.sizey()-1; j++) {
			for(size_t k(1); k<_field.sizez()-1; k++) {
				if(z(k) <= mountain.alt(x(i), y(j))) {
					_field(i,j,k).laplacian( Vec2(0.0, 0.0) );
				} else {
					_field(i,j,k).laplacian(finite_diff(i,j,k));
				}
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
				_field(i,j,k).potential(_field(i,j,k).potential() + epsilon*_field(i,j,k).laplacian());
			}
		}
	}
}
Vec2 PotentialField::finite_diff(const size_t i, const size_t j, const size_t k) const {
	return _field(i-1,j,k).potential() + _field(i,j-1,k).potential() + _field(i,j,k-1).potential() -6*_field(i,j,k).potential() + _field(i+1,j,k).potential() + _field(i,j+1,k).potential() + _field(i,j,k+1).potential();
}

void PotentialField::solve(const double epsilon, const double precision, const int max_iter, const bool verbal, const Mount& mountain) {
	int counter(1);
	do {
		calculate_laplacian(mountain);
		iteration(epsilon);
		counter++;
		if(verbal) {
			cout << counter << " " << error() << endl;
			/*cout << counter << " : Potentiel" << endl << endl;
			aff_potential();
			cout << endl << counter << " : Laplacien" << endl << endl;
			aff_laplacian();
			cout << endl << endl;*/
		}
	} while(error() > precision && counter <= max_iter);
}

array<double, 3> PotentialField::wind_speed(const size_t i, const size_t j, const size_t k) const {
	array<double, 3> speed = {0.0, 0.0, 0.0};
	if(i==0 || j==0 || k==0 || i==_field.sizex()-1 || j==_field.sizey()-1 || k==_field.sizez()-1) {
		speed[0] = _v * x(i);
		speed[1] = _v * y(j);
		speed[2] = _v * z(k);
	} else {
		speed[0] = (_field(i,j+1,k).potential().y()
				  - _field(i,j-1,k).potential().y()
				  - _field(i,j,k+1).potential().x()
				  + _field(i,j,k-1).potential().x())/(2.0*_lambda);
		speed[1] = (-_field(i+1,j,k).potential().y()
				  + _field(i-1,j,k).potential().y())/(2.0*_lambda);
		speed[2] = (_field(i+1,j,k).potential().x()
				  - _field(i-1,j,k).potential().x())/(2.0*_lambda);
	}
	return speed;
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

void PotentialField::aff_all() const {
	array<double, 3> speed = {0.0, 0.0, 0.0};
	for(size_t i(0); i<_field.sizex(); i++) {
		for(size_t j(0); j<_field.sizey(); j++) {
			for(size_t k(0); k<_field.sizez(); k++) {
				speed = wind_speed(i,j,k);
				cout << i << " " << j << " " << k << " "
					 <<_field(i,j,k).potential().x() << " " << _field(i,j,k).potential().y() << " "
					 << speed[0] << " " << speed[1] << " " << speed[2] << " "
					 << speed[0]*speed[0]+speed[1]*speed[1]+speed[2]*speed[2] << endl;
			}
			cout << endl;
		}
	}
}
