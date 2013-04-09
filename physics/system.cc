#include "system.hh"
using namespace std;

System::System() : _sky(0, 0, 0, 0.0), _potentialField(0, 0, 0, 0.0), _mount(0.0, 0.0, 0.0, 0.0, 0.0) {}

System::System(size_t i, size_t j, size_t k, double lambda, double x0, double y0, double H, double sigma_x, double sigma_y) :
	_potentialField(i, j, k, lambda), _sky(i, j, k, lambda), _mount(x0, y0, H, sigma_x, sigma_y) {}

void System::init(double plainWindSpeed, const double epsilon, const double precision, const int max_iter, const bool verbal, double plainTemperature, double plainPressure, double humidity) {
	_potentialField.init(plainWindSpeed, _mount);
	_potentialField.solve(epsilon, precision, max_iter, verbal, _mount);
	//_sky.setWindSpeeds(_potentialField);
	//_sky.initialize(plainTemperature, plainPressure, plainWindSpeed, humidity);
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
