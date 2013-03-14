#include "vec2.hh"
#include <iostream>

using namespace std;

int main()
{
	vec2 vect0;
	vec2 vect1(1.0, 2.0);
	vec2 vect2(2.6, 3.5);
	vec2 vect3(vect1);
	
	cout << " Vecteur 0 : " << vect0 << endl;
	cout << " Vecteur 1 : " << vect1 << endl;
	cout << " Vecteur 2 : " << vect2 << endl;
	cout << " Vecteur 3 : " << vect3 << endl;
	
	cout << "Le vecteur 1 est " ;
	if (vect1 == vect2)
		cout << "egal au vecteur 2." << endl;
	else
		cout << "different du";

	cout << " vecteur 2, " << endl << "et est ";

	if (vect1 == vect3)
		cout << "egal au";
	else
		cout << "different du";
	cout << " vecteur 3." << endl;
		
	cout << "Le vecteur 2 est " ;
	if (vect2 == vect3)
		cout << "egal au vecteur 3." << endl;
	else
		cout << "different du vecteur 3." << endl;
	
	cout << endl << "L'addition de " << vect1 << " et de " << 
	vect2 << " est: " << vect1 + vect2;
	cout << endl << "L'addition de " << vect2 << " et de " << 
	vect1 << " est: " << vect2 + vect1;
	cout << "L'addition de " << vect1 << " et de " <<
	vect0 << " est: " <<	vect1 + vect0; // L'addition du vecteur nul a tout autre vecteur ne modifie pas ce dernier
	cout << "La soustraction de " << vect1 << " et de " <<
	vect2 << " est: " << vect1 - vect2;
	cout << "La soustraction de " << vect1 << " a lui meme est: " 
	<< vect1 - vect1; // La soustraction d'un vecteur a lui-meme donne le vecteur nul
	cout << "L'oppose de " << vect1 << " est: " << -vect1;
	cout << "L'addition de l'oppose de " << vect2 << " et de " <<
	vect1 << " est: " << -vect2 + vect1;
	cout << "La multiplication de " << vect1 << " par 3 est: " << vect1 * 3.0;
	cout << "Le produit scalaire de " << vect1 << " par " << vect2 << " est: " << vect1.dot(vect2) << endl;
	cout << "Le produit scalaire de " << vect2 << " par " << vect1 << " est: " << vect2.dot(vect1) << endl;
	cout << "La norme de " << vect1 << " au carre est: " << vect1.lengthSquared() << endl;
	cout << "La norme de " << vect2 << " est: " << vect2.length() << endl;
	
	vect0 = vect1 = vect2 = vect3 = vec2(1.0, 0.0);

	cout << " Vecteur 0 : " << vect0 << endl;
	cout << " Vecteur 1 : " << vect1 << endl;
	cout << " Vecteur 2 : " << vect2 << endl;
	cout << " Vecteur 3 : " << vect3 << endl;

	return 0;
}
