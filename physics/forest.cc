#include "forest.hh"
#include <iterator>
#include <cmath>

constexpr double linear_fit(double input, double input_min, double input_max, double output_min, double output_max)
{
	return (input - input_min) / (input_max - input_min) * (output_max - output_min) + output_min;
}

Plant::Plant(const Forest* forest, double x, double y) :
	m_x(x),
	m_y(y),
	m_age(0.0),
	m_fertile(true),
	m_forest(forest)
{
	//m_soil = m_forest->ground()->type(m_x, m_y);
}

Plant::~Plant()
{
}

bool Plant::grow(double dt, std::back_insert_iterator<std::list<Plant*>> back_it) // dt donné en secondes
{
	// calculer les chances de survivre par seconde puis adapter avec dt
	double alive = std::pow(probability_of_surviving(), dt);
	
	// lancer les dès
	if (rdm::canonical() > alive)
		return false;
	
	// faire grandir
	m_age += rate_of_growth() * dt;
	
	// lancer des graines
	if (m_age >= 1.0 && m_fertile) {
		m_fertile = false;
		int n = number_of_seeds();
		for (int i = 0; i < n; ++i) {
			Vec2 p = random_seed_throw() + Vec2(m_x, m_y);
			// copie dynamique
			back_it = kid(p.x(), p.y());
		}
	}
	return true;
}

Beech::Beech(const Forest* forest, double x, double y) :
	Plant(forest, x, y)
{
}

double Beech::probability_of_surviving()
{
	// fit l'age de l'échelle [0,1] -> [0.5,1]
	double fct = linear_fit(m_age, 0.0, 1.0, 0.5, 1.0);
	// dans l'ordre : rocky , arid, fertile
	return fct * dot(m_soil, Vec3d(0.8, 0.9, 0.95));
}

double Beech::rate_of_growth()
{
	// une minute et un peu plus  1/60 -> 1/120
	return 1.0 / 60.0 - m_age / 120.0;
}

int Beech::number_of_seeds()
{
	// dans l'ordre : rocky , arid, fertile
	return dot(m_soil, Vec3d(1, 2, 3));
}

Vec2 Beech::random_seed_throw()
{
	return Vec2::polar(rdm::normal(5.0, 2.0), rdm::uniform(0, 2.0 * M_PI));
}

double Beech::initial_number()
{
	return 0.5;
}

double Beech::width() const 
{
	return 1.0;
}

double Beech::height() const
{
	return 1.5;
}

Beech* Beech::kid(double x, double y) const 
{
	return new Beech(m_forest, x, y);
}

Forest::Forest(const Ground* ground) :
	m_ground(ground)
{
}

Forest::~Forest()
{
	for (auto p : m_plants) delete p;
}

void Forest::init() 
{
	Beech beech(this, 0.0, 0.0);
	
	int n = std::round(beech.initial_number() * m_ground->sizei() * m_ground->sizej());
	for (; n > 0; --n) {
		m_plants.push_back(beech.kid(rdm::uniform(0.0, m_ground->sizei() - 1.0), 
		                             rdm::uniform(0.0, m_ground->sizej() - 1.0)));
	}
}

void Forest::grow(double dt)
{
	std::back_insert_iterator<std::list<Plant*>> back_it(m_plants);
	for (auto it = m_plants.begin(); it != m_plants.end(); ) {
		if (!(*it)->grow(dt, back_it)) {
			delete *it;
			it = m_plants.erase(it);
		} else {
			++it;
		}
	}
}
