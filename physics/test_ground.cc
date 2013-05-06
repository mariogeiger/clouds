#include <iostream>
#include "system.hh"
using namespace std;

int main() {
	System monde();
	monde.init(false);
	monde.evolve();
	monde.affiche();
	return 0;
}
