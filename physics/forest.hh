#ifndef __FOREST_HH__
#define __FOREST_HH__

#include "vec3.hh"
#include "vec2.hh"
#include "ground.hh"
#include "random.hh"
#include <vector>
#include <list>
#include <random>

class Plant;
class Forset;

class Species
{
public:
	Species(const Ground* ground);
	virtual ~Species();
	bool grow(Plant* plant, double dt, std::back_insert_iterator<std::list<Plant>> back_it);
	
	virtual double probability_of_surviving(Plant* plant) = 0; // 0 = mort, 1 = vivant (toutes les secondes)
	virtual double rate_of_growth(Plant* plant) = 0; // par seconde
	virtual int number_of_seeds(Plant* plant) = 0; // nombres de graines lachées
	virtual Vec2 random_seed_throw(Plant* plant) = 0; // lancé aléatoire, la plante et toujours en (0,0)
	virtual double initial_number() = 0; // nombre initial de plantes par cases de terrain
	virtual double width() = 0;
	virtual double height() = 0;
protected:
	const Ground *m_ground;
};

class Beech : public Species
{
public:
	Beech(const Ground* ground);
	double probability_of_surviving(Plant* plant) override;
	double rate_of_growth(Plant* plant) override;
	int number_of_seeds(Plant* plant) override;
	Vec2 random_seed_throw(Plant* plant) override;
	double initial_number() override;
	double width() override;
	double height() override;
private:
	rdm::Normal m_radius_throw;
	rdm::Uniform m_angle_throw;
};

class Plant 
{
public:
	Plant(Species* species, double x, double y, const Ground *m_ground);
	
	bool grow(double dt, std::back_insert_iterator<std::list<Plant>> back_it); // return flase if die
	
	inline double age() const { return m_age; }
	inline double size() const { return std::min(m_age, 1.0); }
	inline double x() const { return m_x; }
	inline double y() const { return m_y; }
	inline Vec3d soil() const { return m_soil; }
	const Species* specy() const { return m_species; }
private:
	Species* m_species;
	double m_age;
	double m_x;
	double m_y;
	bool m_fertile;
	Vec3d m_soil;
	friend Species;
};

class Forest 
{
public:
	Forest(const Ground* ground);
	~Forest();
	void init();
	void grow(double dt);
	
	const std::vector<Species*>& species() const;
	const std::list<Plant>& plants() const;
private:
	std::vector<Species*> m_species;
	std::list<Plant> m_plants;
	const Ground *m_ground;
};

#endif
