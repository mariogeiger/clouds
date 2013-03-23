#ifndef __SKY_H__
#define __SKY_H__

#include "constants.hh"
#include "array3d.hh"

class CubedAir {
public:
	CubedAir();
	void initialize(double x, double y, double z
	              , double plainTemperature, double plainPressure
	              , double humidity, double plainEnthalpy, double bernouilliConstant);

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

class Sky : public Array3D<CubedAir> {
public:
	Sky(size_t nx, size_t ny, size_t nz, double lambda, double windSpeed);

	void resize(size_t sizex, size_t sizey, size_t sizez) = delete;
	CubedAir *data() = delete;
	
	void initialize(double plainTemperature, double plainPressure, double plainWindSpeed, double humidity);

	double iToX(size_t i) const;
	double jToY(size_t j) const;
	double kToZ(size_t k) const;

private:
	double _lambda;
	
	double _plainEnthalpy;
	double _bernouilliConstant;
};

inline double Sky::iToX(size_t i) const {
	return i * _lambda;
}
inline double Sky::jToY(size_t j) const {
	return (j - (sizey() - 1) / 2.0) * _lambda;
}
inline double Sky::kToZ(size_t k) const {
	return k * _lambda;
}

#endif
