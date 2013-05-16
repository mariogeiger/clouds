#include "forest.hh"
#include <random>
#include <functional>
using namespace std;

Forest::Forest() : _plants(vector<Plant>()) {}

void Forest::init(const Ground& ground) {
	_plants = vector<Plant>();
	
	double t(0.1);
	double x(0.0);
	double y(0.0);
	
	random_device rd;
	unsigned int seed(rd());
	default_random_engine generator(seed);
	uniform_real_distribution<double> uniform(0,1);
	auto u_param(bind(uniform,generator));
	
	for(size_t i(0); i<ground.sizei(); i++) {
		for(size_t j(0); j<ground.sizej(); j++) {
			while( i <= ground.at(i,j).get_vegetation() ) {
				x = (u_param()-1./2.)*i;									// Carré centré en (i,j), donc dommaine [i-1/2 , i+1/2] x [j-1/2 , j+1/2]
				y = (u_param()-1./2.)*j;
				
				_plants.push_back(new_tree(ground.at(i,j),u_param(),x,y));	// Plantation d'un arbre et de trois petites plants pour chaque 0.1 de végétation.
				for(int k(1); k<=3; k++) {
					_plants.push_back(new_herb(ground.at(i,j),x,y));
				}
				
				t += 0.1;
			}
			t = 0.1;
		}
	}
}

Plant Forest::new_tree(const GroundCell& soil, double u, double x, double y) const {
	switch(soil.get_type()) {
		case GroundCell::fertile :
			if(u<0.75) return Plant(Plant::Plant_Types::oak, soil, x, y);
			else if(u<0.9) return Plant(Plant::Plant_Types::birch, soil, x, y);
			else return Plant(Plant::Plant_Types::fir, soil, x, y);
		break;
		case GroundCell::arid :
			if(u<0.7) return Plant(Plant::Plant_Types::birch, soil, x, y);
			else if(u<0.85) return Plant(Plant::Plant_Types::oak, soil, x, y);
			else return Plant(Plant::Plant_Types::fir, soil, x, y);
		break;
		case GroundCell::rocky :
			if(u<0.75) return Plant(Plant::Plant_Types::fir, soil, x, y);
			else if(u<0.9) return Plant(Plant::Plant_Types::birch, soil, x, y);
			else return Plant(Plant::Plant_Types::oak, soil, x, y);
		break;
	}
	return Plant(Plant::Plant_Types::oak, soil, x, y);
}
Plant Forest::new_herb(const GroundCell& soil, double x, double y) const {
	switch(soil.get_type()) {
		case GroundCell::fertile :
			return Plant(Plant::Plant_Types::grass, soil, x, y);
		break;
		case GroundCell::arid :
			return Plant(Plant::Plant_Types::bush, soil, x, y);
		break;
		case GroundCell::rocky :
			return Plant(Plant::Plant_Types::moss, soil, x, y);
		break;
	}
	return Plant(Plant::Plant_Types::bush, soil, x, y);
}

void Forest::grow() {
	for(size_t i(0); i<_plants.size(); i++) { _plants[i].grow(); }
}
void Plant::grow() {
	_age += 1;
	switch(_species) {
		case oak :
			
		break;
	}
	if(_size > 1) _size = 1;
}

Plant::Plant(Plant::Plant_Types type, const GroundCell& soil, double x, double y) : _species(type), _age(0.0), _size(0.0), _x(x), _y(y), _soil(soil) {}
