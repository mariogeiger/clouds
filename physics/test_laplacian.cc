#include "potential.hh"
#include "mount.hh"
#include <fstream>
#include <string>
#include <cmath>
using namespace std;

int main() {
	Mount montagne(15.0, 15.0, 15.0, 5.0, 5.0);
	PotentialField champ(30, 30, 30, 20.0/29.0);
	champ.init(20.0, montagne);
	
	champ.solve(0.1, pow(20.0/29.0, 4)*0.0004, 5000, true, montagne);
	
	champ.aff_all();
}
