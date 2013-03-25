#include <iostream>
#include "sky.hh"
using namespace std;

int main()
{
	//                    +------------ lambda
	//                    v     v------ vitesse du vent
	Sky sky(32, 32, 32, 10.0, 20.0);
	
	//               +------------------------------------------ temperature dans la plaine
	//               |               +-------------------------- pression dans la plaine
	//               |               |            +------------- vitesse du vent dans la plaine
	//               v               v            v       v----- humidite
	sky.initialize(283.0, Physique::pressureRef, 15.0, 7.0e-3);
	for(size_t i = 0; i < sky.sizei(); ++i)
	for(size_t j = 0; j < sky.sizej(); ++j)
	for(size_t k = 0; k < sky.sizek(); ++k)
		cout << i + 1 << " " << j + 1 << " " << k + 1 << " " << sky.at(i, j, k).windSpeedSquared() << " "
		                                                     << sky.at(i, j, k).enthalpy() << " "
		                                                     << sky.at(i, j, k).temperature() << " "
		                                                     << sky.at(i, j, k).pressure() << " "
		                                                     << sky.at(i, j, k).partialPressure() << " "
		                                                     << sky.at(i, j, k).vaporPressure() << " "
		                                                     << (sky.at(i, j, k).liquidState() > 1 ? 1 : 0) << endl;
}
