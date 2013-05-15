#ifndef __PLANT__
#define __PLANT__

#include "ground.hh"
#include <vector>

class Plant {
	public:
		enum Plant_Types { oak /*! chêne */, beech /*! hêtre */, fir /*! sapin */, grass /*! herbe */, bush /*! buisson */, moss /*! mousse */}; //! Exotique n'est-ce-pas
		Plant(Plant_Types type, GroundCell& soil, double x, double y);
		
		void grow();
		
		Plant_Types get_species() const { return _species; }
		double age() const { return _age; }
		double size() const { return _size; }
		double x() const { return _x; }
		double y() const { return _y; }
		GroundCell& soil() const { return _soil; }
	private:
		Plant_Types _species;
		double _age;
		double _size; 		// in [0,1]
		double _x;
		double _y;
		GroundCell& _soil;
};

class Forest {
	public:
		Forest(const Ground& ground);
		void init(const Ground& ground);
		void grow();
	private:
		Plant new_tree(const GroundCell& soil, double u, double x, double y) const;
		Plant new_herb(const GroundCell& soil, double x, double y) const;
	
		std::vector<Plant> _plants;
};

#endif
