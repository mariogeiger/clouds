#include <iostream>
#include "ground.hh"
using namespace std;

int main() {
	Ground terrain(3,3,20./29.);
	terrain.set_vegetations();
	for(int i(0); i <= 100; i++) {
		terrain.evolve();
		terrain.draw(cout);
		cout << endl;
	}
	return 0;
}
