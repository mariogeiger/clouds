#ifndef __SKY_H__
#define __SKY_H__

#include "constants.hh"
#include "worldcube.hh"
#include "potential.hh"
#include "drawable.hh"

class CubeAir : public Drawable {
public:
	CubeAir();
	void initialize(double x, double y, double z
	              , double plainTemperature, double plainPressure
	              , double humidity, double plainEnthalpy, double bernouilliConstant);

	void draw(std::ostream& out) const override;

	inline double windSpeedSquared() const { return _windSpeedSquared; }
	inline double enthalpy() const { return _enthalpy; }
	inline double temperature() const { return _temperature; }
	inline double pressure() const { return _pressure; }
	inline double partialPressure() const { return _partialPressure; }
	inline double vaporPressure() const { return _vaporPressure; }
	inline double liquidState() const { return _liquidState; }
	
	inline void setWindSpeedSquared(double windSpeedSquared) { _windSpeedSquared = windSpeedSquared; }
private:
	double _windSpeedSquared;
	double _enthalpy;
	double _temperature;
	double _pressure;
	double _partialPressure;
	double _vaporPressure;
	double _liquidState; // > 1  => liquid
};

class Sky : public WorldCube<CubeAir>, public Drawable {
public:
	Sky(size_t nx, size_t ny, size_t nz, double lambda, double windSpeed);
	Sky(size_t nx, size_t ny, size_t nz, double lambda);
	explicit Sky(const PotentialField& pot);
	Sky(const Sky&) = delete;
	Sky& operator =(const Sky&) = delete;
	
	void initialize(double plainTemperature, double plainPressure, double plainWindSpeed, double humidity);
	void setWindSpeeds(const PotentialField& pot);
	
	void draw(std::ostream& out) const override;

private:
	double _plainEnthalpy;
	double _bernouilliConstant;
};

#endif
