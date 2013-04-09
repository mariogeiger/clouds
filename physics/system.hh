#ifndef __SYSTEM__
#define __SYSTEM__

#include "potential.hh"
#include "sky.hh"
#include "mount.hh"
#include <iostream>

class System {
	public:
		System();
		System(size_t i, size_t j, size_t k, double lambda, double x0, double y0, double H, double sigma_x, double sigma_y);
		System(const System&) = delete;
		System& operator=(const System&) = delete;
		
		inline const PotentialField& getField() const { return _potentialField; }		//Passage par référence ?
		inline const Sky& getSky() const { return _sky; }
		inline const Mount& getMount() const { return _mount; }
		
										//Méthode dessine en suspens; répondre à la question P10.5.
		void init(double plainWindSpeed, const double epsilon, const double precision, const int max_iter, const bool verbal, double plainTemperature, double plainPressure, double humidity);
		void evolve();
		
		friend std::ostream& operator<<(const std::ostream& out, const System& syst);
		
	private:	
		PotentialField _potentialField;
		Sky _sky;
		Mount _mount;
};

#endif
