#include "ground.hh"
#include <cmath>
using namespace std;

GroundCell::GroundCell(Ground* soil) : _vegetation(0.), _soil(soil) {}

// méthode pour changer la végétation; vérifie que le paramètre est dans le bon intervalle [0,1]
void GroundCell::set_vegetation(float vege) {
	if(vege <= 0.) _vegetation = 0;
	else if(vege >= 1.) _vegetation = 1;
	else _vegetation = vege;
}

RockyGround::RockyGround(Ground* soil) : GroundCell(soil) {}
AridGround::AridGround(Ground* soil) : GroundCell(soil) {}
FertileGround::FertileGround(Ground* soil) : GroundCell(soil) {}

// initialisation du niveau de végétation
void RockyGround::init_vegetation() {
	set_vegetation(rdm::normal(0.3,0.01));
}
void AridGround::init_vegetation() {
	set_vegetation(rdm::normal(0.5,0.03));
}
void FertileGround::init_vegetation() {
	set_vegetation(rdm::normal(0.7,0.05));
}

// évolution du niveau de végétation ; augmentation proportionnelle à la quantité de pluie
void RockyGround::evolve_vegetation(double nb_rain, size_t , size_t ) {
	if(nb_rain > 0) set_vegetation(_vegetation + nb_rain*0.005);
	else set_vegetation(_vegetation/1.01);
}
void AridGround::evolve_vegetation(double nb_rain, size_t i, size_t j) {
	if(nb_rain > 0) {
		int sides(0);
		double sum(0.);
		
		if(i > 0) { sides++; sum += _soil->at(i-1,j)->get_vegetation(); }
		if(i+1 < _soil->sizei()) { sides++; sum += _soil->at(i+1,j)->get_vegetation(); }
		if(j > 0) { sides++; sum += _soil->at(i,j-1)->get_vegetation(); }
		if(j+1 < _soil->sizej()) { sides++; sum += _soil->at(i,j+1)->get_vegetation(); }
		
		set_vegetation(_vegetation + nb_rain*0.0075*(sum + _vegetation)/(sides+1));
	} else { set_vegetation(_vegetation/1.005); }
}
void FertileGround::evolve_vegetation(double nb_rain, size_t , size_t ) {
	if(nb_rain > 0) set_vegetation(_vegetation*(1 + 0.005*nb_rain));
	else  set_vegetation(_vegetation/1.001);
}

Ground::Ground(size_t Nx, size_t Ny, double lambda) : WorldCube(Nx, Ny, 1, lambda) {}

// initialisation du sol (détermination des types de terrains et niveau de végétation initial)
void Ground::init(const Mount* mountain, double limit_alt) {
	double u(0.);
	double curr_alt(0.);
	
	for(size_t i(0); i<sizei(); i++) {
		for(size_t j(0); j<sizej(); j++) {
			curr_alt = mountain->alt(i,j);
			if(curr_alt >= limit_alt)
				_d(i,j,0) = new RockyGround(this);
			else {
				u = rdm::canonical();
				if(u < 1-sqrt(2*curr_alt/limit_alt - pow(curr_alt/limit_alt,2)))
					_d(i,j,0) = new FertileGround(this);
				else if(u < 2-sqrt(2*curr_alt/limit_alt - pow(curr_alt/limit_alt,2))-sqrt(1-pow(curr_alt/limit_alt,2)))
					_d(i,j,0) = new RockyGround(this);
				else
					_d(i,j,0) = new AridGround(this);
			}
			at(i,j)->init_vegetation();
		}
	}
}

// évolution du niveau de végétation dans chaque cellule de terrain (selon la pluie);
void Ground::evolve(Sky& sky) {
	double rain(0.);
	for(size_t i(0); i<sizei(); i++) {
		for(size_t j(0); j<sizej(); j++) {
			for(size_t k(0); k<sky.sizek(); k++) {
				if(sky.at(i,j,k).liquidState() >= 1.1) {
					rain += 1;
					sky.rain(i,j,k);
				}
			}
			at(i,j)->evolve_vegetation(rain, i, j);
			rain = 0.;
		}
	}
}

// retourne un vecteur interpolé (rocky, arid, fertile)
Vec3d Ground::soil(double i, double j) const
{
	// fi <= i <= ci
	int fi = std::floor(i);
	int ci = std::ceil(i);
	// fj <= j <= cj
	int fj = std::floor(j);
	int cj = std::ceil(j);
	
	// si on sort du monde on retourne fertile (dans la plaine)
	if (fi < -1 || fj < -1 || ci > (int)sizei() || cj > (int)sizej()) {
		return Vec3d(0.0, 0.0, 1.0);
	}
	
	// si on est sur le bord on interpole pas
	if (fi < 0)
		fi = ci = 0;
	if (fj < 0)
		fj = cj = 0;
	
	if (ci >= (int)sizei())
		ci = fi = sizei() - 1;
	if (cj >= (int)sizej())
		cj = fj = sizej() - 1;
	
	// pas besoin d'interpolation
	if (fi == ci && fj == cj) {
		return at(ci, cj)->soil();
	}
	
	i -= fi; // in [0,1[
	j -= fj; // in [0,1[

	Vec3d a = at(ci, cj)->soil();
	Vec3d b = at(fi, cj)->soil();
	Vec3d c = at(fi, fj)->soil();
	Vec3d d = at(ci, fj)->soil();

	return (1.0-i)*(1.0-j) * a
	     +    i   *(1.0-j) * b
	     +    i   *   j    * c
	     + (1.0-i)*   j    * d;
}

// méthode d'affichage en mode texte
void Ground::draw(ostream& out) const {
	out << "A ground; for each point, position (x,y), soil type and vegetation level :" << endl;
	for(size_t i(0); i<sizei(); i++) {
		for(size_t j(0); j<sizej(); j++) {
			out << iToX(i) << " " << jToY(j) << " " << at(i,j)->type_name() << " " << at(i,j)->get_vegetation() << endl;
		}
		out << endl;
	}
	out << endl;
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
