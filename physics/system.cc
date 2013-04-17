#include "system.hh"
using namespace std;

System::System() : _sky(nullptr), _potentialField(nullptr), _mount(nullptr) {}

System::System(Sky& sky, PotentialField& field, Mount& mountain)
 : _sky(&sky), _potentialField(&field), _mount(&mountain) {}

void System::init(double plainWindSpeed, const double epsilon, const double precision, const int max_iter, double plainTemperature, double plainPressure, double humidity, const bool verbal) {
	_potentialField->init(plainWindSpeed, _mount);
	_potentialField->solve(epsilon, precision, max_iter, verbal, _mount);
	_sky->setWindSpeeds(_potentialField);
	_sky->initialize(plainTemperature, plainPressure, plainWindSpeed, humidity);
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
