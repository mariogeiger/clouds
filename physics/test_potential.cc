#include "potential.hh"
#include "mount.hh"
#include <fstream>
#include <string>
using namespace std;

int main() {
	Mount montagne(15.0, 15.0, 15.0, 5.0, 5.0);
	PotentialField champ(30, 30, 30, 20.0/29.0);
	champ.init(15.0, montagne);
	champ.calculate_laplacian();
	champ.aff_potential();
}
