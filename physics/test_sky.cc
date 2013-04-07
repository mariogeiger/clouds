#include <iostream>
#include "sky.hh"
#include "mount.hh"
#include "potential.hh"
using namespace std;

int main()
{
	// copié de test_laplacian.cc
	Mount m(15.0, 15.0, 15.0, 5.0, 5.0);
	PotentialField pot(30, 30, 30, 20.0/29.0);
	pot.init(20.0, m);
	pot.solve(0.1, pow(20.0/29.0, 4)*0.0001, 5000, false, m);

	Sky sky(pot);
	
	//               +-------------------------------------- temperature dans la plaine
	//               |         +---------------------------- pression dans la plaine
	//               |         |      +--------------------- vitesse du vent dans la plaine
	//               v         v      v       v------------- humidite
	sky.initialize(284.5, 101325.0, 15.0, 8.0e-3);
	for(size_t i = 0; i < sky.sizei(); ++i)
	for(size_t j = 0; j < sky.sizej(); ++j)
	for(size_t k = 0; k < sky.sizek(); ++k)
		cout << i + 1 << " " << j + 1 << " " << k + 1 << " " << sky.at(i, j, k).windSpeedSquared() << " "
		                                                     << sky.at(i, j, k).enthalpy() << " "
		                                                     << sky.at(i, j, k).temperature() << " "
		                                                     << sky.at(i, j, k).pressure() << " "
		                                                     << sky.at(i, j, k).partialPressure() << " "
		                                                     << sky.at(i, j, k).vaporPressure() << " "
		                                                     << (sky.at(i, j, k).liquidState() > 1 ? '1' : '0') << endl;
	return 0;
}
