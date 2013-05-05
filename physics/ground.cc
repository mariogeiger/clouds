#include "ground.hh"
#include <random>
#include <functional>
using namespace std;

Ground::Ground(size_t Nx, size_t Ny, double lambda) : WorldCube(Nx, Ny, 1, lambda) {}

void Ground::set_vegetations() {
	random_device rd;
	unsigned int seed(rd());
	default_random_engine generator(seed);
	
	normal_distribution<double> rocky_dist(0.3,0.01);
	normal_distribution<double> arid_dist(0.5,0.03);
	normal_distribution<double> fertile_dist(0.7,0.05);
	auto rocky(bind(rocky_dist,generator));
	auto arid(bind(arid_dist,generator));
	auto fertile(bind(fertile_dist,generator));		//! A améliorer... Classe pour l'aléatoire ?
	
	for(size_t i(0); i<sizei(); i++) {
		for(size_t j(0); j<sizej(); j++) {
			switch(_d(i,j,0).get_type()) {
				case 1 :
					_d(i,j,0).set_vegetation(rocky());
				break;
				case 2 :
					_d(i,j,0).set_vegetation(arid());
				break;
				case 3 :
					_d(i,j,0).set_vegetation(fertile());
				break;
			}
		}
	}
}

void Ground::evolve() {
	Ground copie(*this);								//!Euh... Ça m'arrangerait que ce constructeur de copie existe en fait...
	
	int sided(4);
	double sidesTotal(0.);
	
	for(size_t i(0); i<sizei(); i++) {					//!A faire dépendre de la pluie... Et conception changera si le fait de pleuvoir est booléen ou une grandeur déterminée.
														//! --> Une méthode ici pour savoir pour chaque parcelle de terrain combien (si) il pleut ? Demande un ciel.
		for(size_t j(0); j<sizej(); j++) {
			switch(at(i,j,0).get_type()) {
				case 1 :
					copie._d(i,j,0).set_vegetation(_d(i,j,0).get_vegetation() + 0.005);
					copie._d(i,j,0).set_vegetation(copie._d(i,j,0).get_vegetation()/1.01);
				break;
				case 2 :
					if(i == 0) sided-- ; else sidesTotal += _d(i-1,j,0).get_vegetation();
					if(j == 0) sided-- ; else sidesTotal += _d(i,j-1,0).get_vegetation();
					if(i == sizei()-1) sided-- ; else sidesTotal += _d(i+1,j,0).get_vegetation();
					if(j == sizej()-1) sided-- ; else sidesTotal += _d(i,j+1,0).get_vegetation();
					
					copie._d(i,j,0).set_vegetation(0.0075*(sidesTotal + _d(i,j,0).get_vegetation())/(sided+1));
					copie._d(i,j,0).set_vegetation(copie._d(i,j,0).get_vegetation()/1.005);
					sided = 4;
					sidesTotal = 0;
				break;
				case 3 :
					copie._d(i,j,0).set_vegetation(at(i,j,0).get_vegetation() * 0.005);
					copie._d(i,j,0).set_vegetation(copie._d(i,j,0).get_vegetation()/1.001);
				break;
			}
		}
	}
	
	*this = copie;
}

void Ground::draw(ostream& out) const {
	out << "A ground; for each point, type and vegetation level :" << endl;
	for(size_t i(0); i<sizei(); i++) {
		for(size_t j(0); j<sizej(); j++) {
			out << iToX(i) << " " << jToY(j) << " " << (at(i,j,0).get_type() == 1 ? "rocky" : (at(i,j,0).get_type() == 2 ? "arid" : "fertile")) << " " << at(i,j,0).get_vegetation() << endl;
		}
	}
}

GroundCell::GroundCell() : _type(1), _vegetation(0.) {}

void GroundCell::set_vegetation(double vege) {
	if(vege <= 0.) _vegetation = 0.;
	else if(vege >= 1.) _vegetation = 1.;
	else _vegetation = vege;
}

void GroundCell::set_type(int t) {
	if(t<=1) _type = 1;
	else if(t>=3) _type = 3;
	else _type = t;
} 
