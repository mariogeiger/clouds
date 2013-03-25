#include "potential.hh"
#include "mount.hh"
#include <fstream>
#include <string>
using namespace std;

int main() {
	double lambda(20.0/29.0);
	Mount montagne(15.0*lambda, 15.0*lambda, 15.0*lambda, 5.0*lambda, 5.0*lambda);
	PotentialField champ(30, 30, 30, 20.0/29.0);
	champ.init(20.0, montagne);
	champ.calculate_laplacian(montagne);
	champ.aff_potential();
}
