#ifndef __SYSTEM__
#define __SYSTEM__

#include "potential.hh"
#include "sky.hh"
#include "mount.hh"

class System {
	public:
		System();
		System(size_t i, size_t j, size_t k, double lambda, double x0, double y0, double H, double sigma_x, double sigma_y);
		System(const System&) = delete;
		System& operator=(System) = delete;
		
		PotentialField& getField();		//Passage par référence ?
		Sky& getSky();
		Mount& getMount();
		
										//Méthode dessine en suspens; répondre à la question P10.5.
		void init(double v, const double epsilon, const double precision, const int max_iter, const bool verbal, double plainTemperature, double plainPressure, double plainWindSpeed, double humidity);
		void evolve();
		
	private:	
		PotentialField _potentialField;
		Sky _sky;
		Mount _mount;
};

#endif
