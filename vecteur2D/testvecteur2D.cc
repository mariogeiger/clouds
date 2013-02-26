#include <iostream>
using namespace std;

#include "vecteur2D.h"

int main() {
	Vecteur2D vect1;
	Vecteur2D vect2;
	Vecteur2D vect3;
	
	vect1.x(1.5); vect1.y(2.0);
	vect2.x(3.8); vect2.y(4.5);
	
	vect3 = vect1;
	
	cout << "Vecteur 1 : ";
	vect1.affiche();
	cout << endl;

	cout << "Vecteur 2 : ";
	vect2.affiche();
	cout << endl;

	cout << "Le vecteur 1 est ";
	if (vect1.compare(vect2)) {
		cout << "égal au";
	} else {
		cout << "différent du";
	}
	cout << " vecteur 2," << endl << "et est ";
	if (not vect1.compare(vect3)) {
		cout << "différent du";
	} else {
		cout << "égal au";
	}
	cout << " vecteur 3." << endl;

	return 0;
}
