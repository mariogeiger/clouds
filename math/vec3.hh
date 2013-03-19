#ifndef __Vec3__
#define __Vec3__

#include <iostream>
#include <cmath>

/* 
 * 3D vector for OpenGL using implicit data sharing to maximize resource usage and minimize copying.
 */
class Vec3
{
private:
	float _x, _y, _z;
	
public:
	// constructeurs
	Vec3();
	Vec3(float __x, float __y, float __z);

	// getters et setters
	inline float x() const { return _x; }
	inline float y() const { return _y; }
	inline float z() const { return _z; }
	inline float x(float __x) { return _x = __x; }
	inline float y(float __y) { return _y = __y; }
	inline float z(float __z) { return _z = __z; }

	// comparaison
	bool operator ==(const Vec3 &v) const;
	bool operator !=(const Vec3 &v) const;

	// addition et soustraction
	Vec3 &operator +=(const Vec3 &v);
	Vec3 &operator -=(const Vec3 &v);
	Vec3 operator -() const;

	// amplification
	Vec3 &operator *=(float k);

	// norme
	float lengthSquared() const;
	float length() const;

	// produit scalaire
	friend float dot(const Vec3 &u, const Vec3 &v);

	// produit vectoriel
	friend Vec3 cross(const Vec3 &u, const Vec3 &v);

	// addition et soustraction
	friend Vec3 operator +(Vec3 u, const Vec3 &v);
	friend Vec3 operator -(Vec3 u, const Vec3 &v);

	// amplification par un scalaire
	friend Vec3 operator *(Vec3 u, float k);
	friend Vec3 operator *(float k, Vec3 v);

	// surcharge pour cout << 
	friend std::ostream &operator <<(std::ostream &out, const Vec3 &v);
};

// implementation inline
inline Vec3::Vec3()
    : _x(0.0), _y(0.0), _z(0.0)
{
}

inline Vec3::Vec3(float __x, float __y, float __z)
    : _x(__x), _y(__y), _z(__z)
{
}

inline bool Vec3::operator ==(const Vec3 &v) const
{
    return _x == v._x && _y == v._y && _z == v._z;
}

inline bool Vec3::operator !=(const Vec3 &v) const
{
    return _x != v._x || _y != v._y || _z != v._z;
}

inline Vec3 &Vec3::operator +=(const Vec3 &v)
{
    _x += v._x; _y += v._y; _z += v._z;
    return *this;
}

inline Vec3 &Vec3::operator -=(const Vec3 &v)
{
    _x -= v._x; _y -= v._y; _z -= v._z;
    return *this;
}

inline Vec3 Vec3::operator -() const
{
    return Vec3(-_x, -_y, -_z);
}

inline Vec3 &Vec3::operator *=(float k)
{
    _x *= k; _y *= k; _z *= k;
    return *this;
}

inline float Vec3::lengthSquared() const
{
    return _x * _x + _y * _y + _z * _z;
}

inline float Vec3::length() const
{
    return std::sqrt(lengthSquared());
}

inline float dot(const Vec3 &u, const Vec3 &v)
{
	return u._x * v._x + u._y * v._y + u._z * v._z;
}

inline Vec3 cross(const Vec3 &u, const Vec3 &v)
{
	return Vec3(u._y * v._z - v._y * u._z
	          , v._x * u._z - u._x * v._z
	          , u._x * v._y - v._x * u._y);
}

inline Vec3 operator +(Vec3 u, const Vec3 &v)
{
	return u += v;
}

inline Vec3 operator -(Vec3 u, const Vec3 &v)
{
	return u -= v;
}

inline Vec3 operator *(Vec3 u, float k)
{
	return u *= k;
}

inline Vec3 operator *(float k, Vec3 v)
{
	return v *= k;
}

inline std::ostream &operator <<(std::ostream &out, const Vec3 &v)
{
    return out << '(' << v._x << ", " << v._y << ", " << v._z << ')';
}

#endif
