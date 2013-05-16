#ifndef __RANDOM_HH__
#define __RANDOM_HH__

#include <random>

namespace rdm {

inline double canonical() // return a number in [0,1[
{
	static std::random_device rdev; // generate the seed
	static std::default_random_engine e(rdev()); // random engine
	return std::generate_canonical<double, 10>(e); // 10 bits of randomness
}

class Uniform // return a number in [a,b[
{
public:
	inline Uniform(double a, double b) : 
		rdev(),
		e(rdev()),
		dis(a, b)
	{
	}
	inline double operator() () 
	{
		return dis(e);
	}
	
private:
	std::random_device rdev; // generate the seed
	std::default_random_engine e; // random engine
	std::uniform_real_distribution<double> dis;
};

class Normal // u = mean, s = standard deviation
{
public:
	inline Normal(double u, double s) : 
		rdev(),
		e(rdev()),
		dis(u, s)
	{
	}
	inline double operator() () 
	{
		return dis(e);
	}
private:
	std::random_device rdev; // generate the seed
	std::default_random_engine e; // random engine
	std::normal_distribution<double> dis;
};

}

#endif
