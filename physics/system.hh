#ifndef __SYSTEM__
#define __SYSTEM__

#include "potential.hh"
#include "sky.hh"
#include "mount.hh"
#include <iostream>

class System {
	public:
		System();
		System(Sky& sky, PotentialField& field, Mount& mountain);
		System(const System&) = delete;
		System& operator=(const System&) = delete;
		
		inline PotentialField* getField() const { return _potentialField; };	//Getters
		inline Sky* getSky() const { return _sky; };
		inline Mount* getMount() const { return _mount; };
		
		inline void set_sky(Sky& sky) { _sky = &sky; };		//Setters, et aussi en version 'move semantics' //C'est juste ??
		inline void move_sky(Sky&& sky) { _sky = &sky; };
		inline void set_potentialField(PotentialField& pot) { _potentialField = &pot; };
		inline void move_potentialField(PotentialField&& pot) { _potentialField = &pot; };
		inline void set_mount(Mount& mountain) { _mount = &mountain; };
		inline void move_mount(Mount&& mountain) { _mount = &mountain; };
		
										//Méthode dessine en suspens; répondre à la question P10.5.
		void init(double plainWindSpeed, const double epsilon, const double precision, const int max_iter, double plainTemperature, double plainPressure, double humidity, const bool verbal = false);
		void evolve();
		
		friend std::ostream& operator<<(const std::ostream& out, const System& syst);
		
	private:	
		PotentialField* _potentialField;
		Sky* _sky;
		Mount* _mount;
};

#endif
