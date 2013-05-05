#include <iostream>
#include "ground.hh"
using namespace std;

int main() {
	Ground terrain(10,10);
	terrain.set_vegetations();
	terrain.draw(cout);
	return 0;
}
