#include "sky.hh"
#include <cmath>
using namespace std;

CubeAir::CubeAir() :
	_windSpeedSquared(0.0),
	_enthalpy(0.0),
	_temperature(0.0),
	_pressure(0.0),
	_partialPressure(0.0),
	_vaporPressure(0.0),
	_liquidState(0.0)
{
}

void CubeAir::initialize(double z
			            , double plainTemperature, double plainPressure
			            , double plainEnthalpy, double bernouilliConstant)
{
	_enthalpy = bernouilliConstant - Physique::g * z - 0.5 * _windSpeedSquared;
	_temperature = 2.0 / 7.0 * Physique::airMolecularWeight * _enthalpy / Physique::R;
	_pressure = plainPressure * pow(_temperature / plainTemperature, 7.0 / 2.0);
	update();
}

void CubeAir::update()
{
	_partialPressure = _humidity * _pressure / (Physique::waterMolecularWeight / Physique::airMolecularWeight + _humidity);
	_vaporPressure = Physique::pressureRef * exp(13.96 - 5208.0 / _temperature);
	_liquidState = _partialPressure / _vaporPressure;
}

void CubeAir::draw(std::ostream& out) const
{
	out << _windSpeedSquared << ' '
	    << _enthalpy << ' ' 
	    << _temperature << ' ' 
	    << _pressure << ' ' 
	    << _partialPressure << ' ' 
	    << _vaporPressure << ' ' 
	    << (_liquidState > 1.0 ? '1':'0');
}

Sky::Sky() : 
	_plainEnthalpy(0.0),
	_bernouilliConstant(0.0)
{
}

Sky::Sky(size_t nx, size_t ny, size_t nz, double lambda, double windSpeed) :
	WorldCube<CubeAir>(nx, ny, nz, lambda),
	_plainEnthalpy(0.0),
	_bernouilliConstant(0.0)
{
	for (auto c : _d) c.setWindSpeed(Vec3d(1.0, 0.0, 0.0) * windSpeed);
}

Sky::Sky(size_t nx, size_t ny, size_t nz, double lambda) :
	WorldCube<CubeAir>(nx, ny, nz, lambda),
	_plainEnthalpy(0.0),
	_bernouilliConstant(0.0)
{
}

Sky::Sky(const PotentialField& pot) :
	WorldCube<CubeAir>(pot.sizei(), pot.sizej(), pot.sizek(), pot.lambda())
{
	setWindSpeeds(pot);
}

void Sky::initialize(double plainTemperature, double plainPressure, double plainWindSpeed, double humidity)
{
	_plainEnthalpy = 7.0 / 2.0 * Physique::R * plainTemperature / Physique::airMolecularWeight;
	_bernouilliConstant = 0.5 * plainWindSpeed * plainWindSpeed + _plainEnthalpy;
	
	for(size_t i = 0; i < sizei(); ++i) {
	for(size_t j = 0; j < sizej(); ++j) {
	for(size_t k = 0; k < sizek(); ++k) {
		_d(i,j,k)._humidity = humidity;
		_d(i,j,k).initialize(kToZ(k), plainTemperature, plainPressure, _plainEnthalpy, _bernouilliConstant);
	}}}
}

void Sky::setWindSpeeds(const PotentialField& pot)
{
	for (size_t i = 0; i < sizei(); ++i) 
	for (size_t j = 0; j < sizej(); ++j)
	for (size_t k = 0; k < sizek(); ++k)
		_d(i,j,k).setWindSpeed(pot.wind_speed(i,j,k));
}

void Sky::evolve()
{
	for (size_t i = 0; i < sizei(); ++i) {
	for (size_t j = 0; j < sizej(); ++j) {
	for (size_t k = 0; k < sizek(); ++k) {
		CubeAir& c = _d(i,j,k);
		Vec3d v = c.windSpeed().normalized();
		size_t ii = std::trunc(i + v.x());
		size_t jj = std::trunc(j + v.y());
		size_t kk = std::trunc(k + v.z());
		if ((ii != i || jj != j || kk != k)
		   && (ii >= 0 && ii < sizei() && jj >= 0 && jj < sizej() && kk >= 0 && kk < sizek())) {
			CubeAir& p = _d(ii,jj,kk);
			// si C est nuageuse mais P ne l’est pas
			if (c.liquidState() > 1.0 && p.liquidState() <= 1.0)
				// diminuer l’humidité de C de 1.7%
				c._humidity *= 0.983;
			// si C n’est pas nuageuse mais P l’est
			if (c.liquidState() <= 1.0 && p.liquidState() > 1.0)
				// augmenter l’humidité de C de 5%
				c._humidity *= 1.05;
		}
	}}}
	for (size_t i = 0; i < sizei(); ++i) {
	for (size_t j = 0; j < sizej(); ++j) {
	for (size_t k = 0; k < sizek(); ++k) {
		_d(i,j,k).update();
	}}}
}

void Sky::draw(std::ostream& out) const
{
	out << "A sky; for each point, position (x,y,z), norm of wind speed, enthalpy, temperature, pressure, partial pressure, vapor pressure, liquid state :" << endl;
	for (size_t i = 0; i < sizei(); ++i) { 
	for (size_t j = 0; j < sizej(); ++j) {
	for (size_t k = 0; k < sizek(); ++k) {
		out << iToX(i) << ' ' << jToY(j) << ' ' << kToZ(k) << ' ';
		out << _d(i, j, k) << endl;
	} out << endl; }}
}
