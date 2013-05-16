#include "forest.hh"
#include <iterator>
#include <cmath>

constexpr double linear_fit(double input, double input_min, double input_max, double output_min, double output_max)
{
	return (input - input_min) / (input_max - input_min) * (output_max - output_min) + output_min;
}

Species::Species(const Ground* ground) :
	m_ground(ground)
{
}

Species::~Species()
{
}

bool Species::grow(Plant* plant, double dt, std::back_insert_iterator<std::list<Plant>> back_it) // dt donné en secondes
{
	// calculer les chances de survivre par seconde puis adapter avec dt
	double alive = std::pow(probability_of_surviving(plant), dt);
	
	// lancer les dès
	if (rdm::canonical() > alive)
		return false;
	
	// faire grandir
	plant->m_age += rate_of_growth(plant) * dt;
	
	// lancer des graines
	if (plant->m_age >= 1.0 && plant->m_fertile) {
		plant->m_fertile = false;
		int n = number_of_seeds(plant);
		for (int i = 0; i < n; ++i) {
			Vec2 p = random_seed_throw(plant) + Vec2(plant->x(), plant->y());
			back_it = Plant(plant->m_species, p.x(), p.y(), m_ground);
		}
	}
	return true;
}

Beech::Beech(const Ground* ground) :
	Species(ground),
	m_radius_throw(5.0, 2.0),
	m_angle_throw(0.0, 2.0 * M_PI)
{
}

double Beech::probability_of_surviving(Plant* plant)
{
	// fit l'age de l'échelle [0,1] -> [0.5,1]
	double fct = linear_fit(plant->age(), 0.0, 1.0, 0.5, 1.0);
	// dans l'ordre : rocky , arid, fertile
	return fct * dot(plant->soil(), Vec3d(0.8, 0.9, 0.95));
}

double Beech::rate_of_growth(Plant* plant)
{
	// une minute et un peu plus  1/60 -> 1/120
	return 1.0 / 60.0 - plant->age() / 120.0;
}

int Beech::number_of_seeds(Plant* plant)
{
	// dans l'ordre : rocky , arid, fertile
	return dot(plant->soil(), Vec3d(1, 2, 3));
}

Vec2 Beech::random_seed_throw(Plant* )
{
	return Vec2::polar(m_radius_throw(), m_angle_throw());
}

double Beech::initial_number()
{
	return 0.5;
}

double Beech::width() 
{
	return 1.0;
}

double Beech::height() 
{
	return 1.5;
}

Plant::Plant(Species* species, double x, double y, const Ground *m_ground) : 
	m_species(species), 
	m_age(0.0), 
	m_x(x), 
	m_y(y),
	m_fertile(true)
{
	//!TODO: besoin du type sous forme de Vec3d
//	m_soil = m_ground->type(m_x, m_y);
}

bool Plant::grow(double dt, std::back_insert_iterator<std::list<Plant>> back_it) 
{
	return m_species->grow(this, dt, back_it);
}

Forest::Forest(const Ground* ground) :
	m_ground(ground)
{
	m_species.push_back(new Beech(ground));
	//m_species.push_back(new Moss(ground));
}

Forest::~Forest()
{
	for (auto ptr : m_species) delete ptr;
}

void Forest::init() 
{
	rdm::Uniform w(0.0, m_ground->sizei() - 1.0);
	rdm::Uniform h(0.0, m_ground->sizej() - 1.0);
	
	for (auto specy : m_species) {
		int n = std::round(specy->initial_number() * m_ground->sizei() * m_ground->sizej());
		for (;0 < n; --n) {
			m_plants.push_back(Plant(specy, w(), h(), m_ground));
		}
	}
}

void Forest::grow(double dt)
{
	std::back_insert_iterator<std::list<Plant>> back_it(m_plants);
	for (auto it = m_plants.begin(); it != m_plants.end(); ) {
		if (!it->grow(dt, back_it))
			it = m_plants.erase(it);
		else
			++it;
	}
}

const std::vector<Species*>& Forest::species() const
{
	return m_species;
}

const std::list<Plant>& Forest::plants() const
{
	return m_plants;
}
