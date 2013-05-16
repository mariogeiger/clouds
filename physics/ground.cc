#include "ground.hh"
#include <cmath>
using namespace std;

NormalDistribution::NormalDistribution(double m, double s)
{
	random_device rd;
	unsigned int seed(rd());
	
	default_random_engine generator(seed);
	_genrator = generator;
	
	normal_distribution<double> distrib(m,s);
	_dist = distrib;
}

float NormalDistribution run() const {
	return _dist(_generator);
}

GroundType::GroundType(double m, double s) : _normalDist(NormalDistribution(m,s)) {}

float GroundType::init_vegetation() const {
	return _dist.run();
}
float Rocky::evolve_vegetation(double curr_veg, double nb_rain, size_t i, size_t j) const {
	return _ground->at(x,y).get_vegetation() + nb_rain*0.005;
}
float Arid::evolve_vegetation(double curr_veg, double nb_rain, size_t i, size_t j) const {
	double sum(0.);
	int sides(0);

	if(i-1 >= 0) { sides += 1; sum += _ground->at(i-1,j).get_vegetation(); }
	if(i+1 < _ground->sizei()) { sides += 1; sum += _ground->at(i+1,j).get_vegetation(); }
	if(j-1 >= 0) { sides += 1; sum += _ground->at(i,j-1).get_vegetation(); }
	if(j+1 < _ground->sizej()) { sides += 1; sum += _ground->at(i,j+1).get_vegetation(); }
	
	return _ground->at(i,j).get_vegetattion() + 0.075*nb_rain*(sum + _ground->at(i,j).get_vegetation())/(1+sides);
}
float Fertile::evolve_vegetation(double curr_veg, double nb_rain, size_t i, size_t j) const {
	return _ground->at(i,j).get_vegetation()*(1 + 0.005*nb_rain);
}


Ground::Ground(size_t Nx, size_t Ny, double lambda) : WorldCube(Nx, Ny, 1, lambda) {}

void Ground::init(const Mount* mountain, double limit_alt) {
	
	
	for(size_t i(0); i<sizei(); i++) {
		for(size_t j(0); j<sizej(); j++) {
			
		}
	}
}

/*
void Ground::init(const Mount* mountain, double limit_alt) {			//! Appelée par le constructeur ?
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
*/

GroundCell::GroundCell() : _type(nullptr), _vegetation(0.) {}

void GroundCell::set_vegetation(float vege) {
	if(vege <= 0.) _vegetation = 0.;
	else if(vege >= 1.) _vegetation = 1.;
	else _vegetation = vege;
}
