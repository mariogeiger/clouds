#include "ground.hh"
#include <random>
#include <functional>
#include <cmath>
using namespace std;

Ground::Ground(size_t Nx, size_t Ny, double lambda) : WorldCube(Nx, Ny, 1, lambda) {}

void Ground::init(const Mount* mountain, double limit_alt) {
	random_device rd;
	unsigned int seed(rd());
	default_random_engine generator(seed);
	
	uniform_real_distribution<double> uniform(0,1);
	auto u_param(bind(uniform,generator));
	
	normal_distribution<double> rocky_dist(0.3,0.01);
	normal_distribution<double> arid_dist(0.5,0.03);
	normal_distribution<double> fertile_dist(0.7,0.05);
	auto rocky(bind(rocky_dist,generator));
	auto arid(bind(arid_dist,generator));
	auto fertile(bind(fertile_dist,generator));
	
	double u(0.);
	double curr_alt(0.);
	for(size_t i(0); i<sizei(); i++) {
		for(size_t j(0); j<sizej(); j++) {
			curr_alt = mountain->alt(i,j);
			if(curr_alt >= limit_alt) {
				_d(i,j,0).set_type(GroundCell::rocky);
				_d(i,j,0).set_vegetation(rocky());
			} else {
				u = u_param();
				if(u < 1-sqrt(2*curr_alt/limit_alt - pow(curr_alt/limit_alt,2))) {
					_d(i,j,0).set_type(GroundCell::fertile);
					_d(i,j,0).set_vegetation(fertile());
				} else if(u < 2-sqrt(2*curr_alt/limit_alt - pow(curr_alt/limit_alt,2))-sqrt(1-pow(curr_alt/limit_alt,2))) {
					_d(i,j,0).set_type(GroundCell::rocky);
					_d(i,j,0).set_vegetation(rocky());
				} else {
					_d(i,j,0).set_type(GroundCell::arid);
					_d(i,j,0).set_vegetation(arid());
				}
			}
		}
	}
}

void Ground::evolve(Sky& sky) {
	auto tmp = _d;
	
	int sided(4);
	double sidesTotal(0.);
	
	for(size_t i(0); i<sizei(); i++) {
		for(size_t j(0); j<sizej(); j++) {
			switch(at(i,j).get_type()) {
				case GroundCell::rocky :
					for(size_t k(0); k<sky.sizek(); k++) {
						if(sky.at(i,j,k).liquidState() > 1.1) {
							tmp(i,j,0).set_vegetation(_d(i,j,0).get_vegetation() + 0.005);
							sky.rain(i,j,k);
						}
					}
					tmp(i,j,0).set_vegetation(tmp(i,j,0).get_vegetation()/1.01);
				break;
				case GroundCell::arid :
					if(i == 0) sided-- ; else sidesTotal += _d(i-1,j,0).get_vegetation();
					if(j == 0) sided-- ; else sidesTotal += _d(i,j-1,0).get_vegetation();
					if(i == sizei()-1) sided-- ; else sidesTotal += _d(i+1,j,0).get_vegetation();
					if(j == sizej()-1) sided-- ; else sidesTotal += _d(i,j+1,0).get_vegetation();
					
					for(size_t k(0); k<sky.sizek(); k++) {
						if(sky.at(i,j,k).liquidState() > 1.1) {
							tmp(i,j,0).set_vegetation(tmp(i,j,0).get_vegetation() + 0.0075*(sidesTotal + tmp(i,j,0).get_vegetation())/(sided+1));
							sky.rain(i,j,k);
						}
					}
					tmp(i,j,0).set_vegetation(tmp(i,j,0).get_vegetation()/1.005);
					sided = 4;
					sidesTotal = 0;
				break;
				case GroundCell::fertile :
					for(size_t k(0); k<sky.sizek(); k++) {
						if(sky.at(i,j,k).liquidState() > 1.1) {
							tmp(i,j,0).set_vegetation(tmp(i,j,0).get_vegetation() * 1.005);
							sky.rain(i,j,k);
						}
					}
					tmp(i,j,0).set_vegetation(tmp(i,j,0).get_vegetation()/1.001);
				break;
			}
		}
	}
	
	_d = tmp;
}

void Ground::draw(ostream& out) const {
	out << "A ground; for each point, position (x,y), soil type and vegetation level :" << endl;
	for(size_t i(0); i<sizei(); i++) {
		for(size_t j(0); j<sizej(); j++) {
			out << iToX(i) << " " << jToY(j) << " " << (at(i,j).get_type() == GroundCell::rocky ? "rocky" : (at(i,j).get_type() == GroundCell::arid ? "arid" : "fertile")) << " " << at(i,j).get_vegetation() << endl;
		}
		out << endl;
	}
}

GroundCell::GroundCell() : _type(GroundCell::fertile), _vegetation(0.) {}

void GroundCell::set_vegetation(double vege) {
	if(vege <= 0.) _vegetation = 0.;
	else if(vege >= 1.) _vegetation = 1.;
	else _vegetation = vege;
}

void GroundCell::set_type(GroundCell::Types t) {
	_type = t;
}

void GroundCell::plants_evolve() {
	
}
