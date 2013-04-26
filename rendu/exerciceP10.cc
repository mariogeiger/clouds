#include "system.hh"
#include <cmath>
#include <iostream>
using namespace std;

			/* Ancienne conception du système, en suivant initialement la donnée de l'exercice P10.
			 * La conception actuelle a été revue à la lumière de la conception générale de notre projet.
			 * Voir les fichiers system.cc, REPONSES.txt & CONCEPTION.txt pour des détails sur la conception finale.
			 * 
			 * Dans cet état antérieur, la classe System ne contentait pour attributs qu'un champ de potentiels, un ciel et une montagne.
			 */

System::System() : _potentialField(0.0, 0.0, 0.0, 0.0), _sky(0.0, 0.0, 0.0, 0.0), _mount(nullptr),
				   _lambda(20./29.), _nx(30), _ny(30), _nz(30),
				   _plainWindSpeed(20.0), _plainTemperature(284.5), _plainPressure(101325.0), _humidity(8e-3),
				   _epsilon(0.1), _precision(pow(20./29, 4)*1e-4), _maxIter(5000) {}

System::~System() { delete _mount; }


double System::get_cloud_at(const int i, const int j, const int k) const { return _sky.at(i,j,k).liquidState(); }

double System::altitude_at(const int i, const int j) const { return _mount->alt(i,j); }


void System::draw(ostream& out) const {
	out << "\tThe system is composed of :" << endl
		
		<< *_mount << endl
		
		;
}
