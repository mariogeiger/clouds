#ifndef __SYSTEM__
#define __SYSTEM__

#include "potential.hh"
#include "sky.hh"
#include "mount.hh"
#include "ground.hh"
#include "forest.hh"
#include "textdrawable.hh"
#include <iostream>

class System : public TextDrawable { //Classe textview pour l'affichage en mode texte...
	public:
		System();//Attributs aux valeurs par défaut,
				 //puis resizés par 'setDimensionDuMonde' ; ciel construit sur champ de potentiel etc.
		~System(); //Doit détruire la montagne !
		
		//Getters utiles pour la vue (nuages, terrain)
		double get_cloud_at(const int i, const int j, const int k) const; //Retourne le liquid_state utiliser '_sky->at(i,j,k).liquidState()' ; idem terrain
		double altitude_at(const int i, const int j) const;
		const PotentialField& potential_field() const;
		const Sky& sky() const;
		const Mount& mount() const;
		const Ground& ground() const;
		const Forest& forest() const;
		int nx() const;
		int ny() const;
		int nz() const;
		
		//Setters
		void set_mount(const Mount& mountain); //copie ! utilise méthide copy de Mount
		void set_mount(Mount&& mountain); //move semantics ! utilise métode move de Mount
		void set_lambda(const double lambda);
		void set_size(const size_t nx, const size_t ny, const size_t nz);
		void set_plain_wind_speed(const double speed);
		void set_plain_temperature(const double temperature);
		void set_plain_pressure(const double pressure);
		void set_humidity(const double humidity);
		void set_epsilon(const double epsilon);
		void set_precision(const double precision);
		void set_max_iter(const unsigned int maxIter);
		
		void init(bool verbal = false);
		void evolve(double dt);
		
		void draw(std::ostream& out) const override;
		
	private:
		PotentialField _potentialField;
		
		Sky _sky;
		
		Mount* _mount;
		
		Ground _ground;
		
		Forest _forest;
		
		double _lambda;
		size_t _nx;
		size_t _ny;
		size_t _nz;
		double _plainWindSpeed;
		double _plainTemperature;
		double _plainPressure;
		double _humidity;
		double _rockLimit;
		
		double _epsilon;
		double _precision;
		unsigned int _maxIter;
};

#endif
