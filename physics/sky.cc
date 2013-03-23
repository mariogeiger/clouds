#include "sky.hh"
#include <cmath>
using namespace std;

CubedAir::CubedAir() :
	_windSpeedSquared(0.0),
	_enthalpy(0.0),
	_temperature(0.0),
	_pressure(0.0),
	_partialPressure(0.0),
	_vaporPressure(0.0),
	_liquidState(0.0)
{
}

void CubedAir::initialize(double x, double y, double z
			            , double plainTemperature, double plainPressure
			            , double humidity, double plainEnthalpy, double bernouilliConstant)
{
	_enthalpy = bernouilliConstant - Physique::g * z - 0.5 * _windSpeedSquared;
	_temperature = 2.0 / 7.0 * Physique::airMolecularWeight / Physique::R * _enthalpy;
	_pressure = plainPressure * pow(_temperature / plainTemperature, 7.0 / 2.0);
	_partialPressure = humidity / (Physique::waterMolecularWeight / Physique::airMolecularWeight + humidity) * _pressure;
	_vaporPressure = Physique::pressureRef * exp(13.96 - 5208.0 / _temperature);
	_liquidState = _partialPressure / _vaporPressure;
}

Sky::Sky(size_t nx, size_t ny, size_t nz, double lambda, double windSpeed) :
	Array3D<CubedAir>(nx, ny, nz),
	_lambda(lambda),
	_plainEnthalpy(0.0),
	_bernouilliConstant(0.0)
{
	for (int i = 0; i < size(); ++i) at(i).setWindSpeedSquared(windSpeed * windSpeed);
}

void Sky::initialize(double plainTemperature, double plainPressure, double plainWindSpeed, double humidity)
{
	_plainEnthalpy = 7.0 / 2.0 * Physique::R / Physique::airMolecularWeight * plainTemperature;
	_bernouilliConstant = 0.5 * plainWindSpeed * plainWindSpeed + _plainEnthalpy;
	
	for(size_t i = 0; i < sizex(); ++i)
	for(size_t j = 0; j < sizey(); ++j)
	for(size_t k = 0; k < sizez(); ++k)
		at(i, j, k).initialize(iToX(i), jToY(j), kToZ(k), plainTemperature, plainPressure, humidity, _plainEnthalpy, _bernouilliConstant);
}
