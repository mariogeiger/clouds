#include "system.hh"
#include <cmath>
using namespace std;

System::System() : _potentialField(0.0, 0.0, 0.0, 0.0), _sky(0.0, 0.0, 0.0, 0.0), _mount(nullptr),
				   _lambda(20./29.), _nx(30), _ny(30), _nz(30),
				   _plainWindSpeed(20.0), _plainTemperature(284.5), _plainPressure(101325.0), _humidity(8e-3),
				   _epsilon(0.1), _precision(pow(20./29, 4)*1e-4), _maxIter(5000) {}

System::~System() { delete _mount; }


double System::get_cloud_at(const int i, const int j, const int k) const { return _sky.at(i,j,k).liquidState(); }

double System::altitude_at(const int i, const int j) const { return _mount->alt(i,j); }


void System::set_mount(const Mount& mountain) { _mount = mountain.copy(); }
void System::set_mount(Mount&& mountain) { _mount = mountain.move(); }
void System::set_lambda(const double lambda) { _lambda = lambda; }
void System::set_size(const size_t nx, const size_t ny, const size_t nz) { _nx = nx; _ny = ny; _nz = nz; }
void System::set_plain_wind_speed(const double speed) { _plainWindSpeed = speed; }
void System::set_plain_temperature(const double temperature) { _plainTemperature = temperature; }
void System::set_plain_pressure(const double pressure) { _plainPressure = pressure; }
void System::set_humidity(const double humidity) { _humidity = humidity; }
void System::set_epsilon(const double epsilon) { _epsilon = epsilon; }
void System::set_precision(const double precision) { _precision = precision; }
void System::set_max_iter(const unsigned int maxIter) { _maxIter = maxIter; }


void System::init() {
	_potentialField.setSize(_nx, _ny, _nz);		//!J'ai ici défini une méthode resize pour PotentialField, utilisant celle l'attribut _d de WorldCube dont elle hérite. Faire pareil pour Sky ?
	_potentialField.setLambda(_lambda);		//!Besoin de cette méthode dans WorldCube..?
	_potentialField.init(_plainWindSpeed, _mount);
	_potentialField.solve(_epsilon, _precision, _maxIter, true, _mount); //!Comment on indique si on veut ou non que solve soit verbeuse ? Encore un attribut ?
	_sky.setSize(_ny, _ny, _nz);
	_sky.setWindSpeeds(_potentialField);
	_sky.initialize(_plainTemperature, _plainPressure, _plainWindSpeed, _humidity);
	//draw();			En suspens
	evolve();
}

void System::evolve() {
	//_sky.evolve();
	//draw();
}

/*ostream& operator<<(const ostream& out, const System& syst) {
	out << "Le système est constitué de :" << endl << endl
		<< "une montagne :" << endl
		<< "x0 = " << syst._mount.x0 << endl
		<< "y0 = " << syst._mount.y0 << endl
		<< "H = " << syst._mount.h << endl
		<< "sigma_x = " << syst._mount.sigma_x << endl
		<< "sigma_y = " << syst._mount.sigma_y << endl << endl
		<< "un champ de potentiels :" << endl
		<< "Nx = " << syst._potentialField.sizei() << endl
		<< "Ny = " << syst._potentialField.sizej() << endl
		<< "Nz = " << syst._potentialField.sizek() << endl;
	aff_potential();
}*/
