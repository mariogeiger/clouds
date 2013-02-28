#include <iostream>
using namespace std;

#include "vecteur2D.h"

	//Définition des méthodes de la class Vecteur2D

void Vecteur2D::affiche() const {
	cout << _x << "  " << _y;
}
bool Vecteur2D::compare(const Vecteur2D& b) const {
	return (_x == b._x) && (_y == b._y);
}

double Vecteur2D::x() const {
	return _x;
}
double Vecteur2D::y() const {
	return _y;
}

void Vecteur2D::x(double nb) {
	_x = nb;
}
void Vecteur2D::y(double nb) {
	_y = nb;
}

Vecteur2D addition(const Vecteur2D& autre) const {
	Vecteur2D reponse;
	reponse._x = _x + autre._x;
	reponse._y = _y + autre._y;
	return reponse;
}
Vecteur2D soustraction(const Vecteur2D& autre) const {
	Vecteur2D reponse;
	reponse._x = _x - autre._x;
	reponse._y = _y - autre._y;
	return reponse;
}
