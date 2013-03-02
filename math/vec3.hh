#ifndef __VEC3__
#define __VEC3__

#include <iostream>
#include <cmath>

class vec3
{
public:
	double x, y, z;

    // constructeurs
    vec3();
    vec3(double _x, double _y, double _z);

    // comparaison
    bool operator ==(const vec3 &v) const;
    bool operator !=(const vec3 &v) const;

    // addition et soustraction
    vec3 &operator +=(const vec3 &v);
    vec3 &operator -=(const vec3 &v);
    vec3 operator +(const vec3 &v) const;
    vec3 operator -(const vec3 &v) const;
    vec3 operator -() const;

    // amplification
    vec3 operator *=(double k);
    vec3 operator *(double k) const;

    // norme
    double lengthSquared() const;
    double length() const;
};

// produit scalaire
double dot(const vec3 &u, const vec3 &v);

// produit vectoriel
vec3 cross(const vec3 &u, const vec3 &v);

// amplification par un scalaire
vec3 operator *(double k, const vec3 &v);

// surcharge pour cout << 
std::ostream &operator <<(std::ostream &out, const vec3 &v);

// implementation inline
inline vec3::vec3()
    : x(0.0), y(0.0), z(0.0)
{
}

inline vec3::vec3(double _x, double _y, double _z)
    : x(_x), y(_y), z(_z)
{
}

inline bool vec3::operator ==(const vec3 &v) const
{
    return x == v.x && y == v.y && z == v.z;
}

inline bool vec3::operator !=(const vec3 &v) const
{
    return x != v.x || y != v.y || z != v.z;
}

inline vec3 &vec3::operator +=(const vec3 &v)
{
    x += v.x; y += v.y; z += v.z;
    return *this;
}

inline vec3 &vec3::operator -=(const vec3 &v)
{
    x -= v.x; y -= v.y; z -= v.z;
    return *this;
}

inline vec3 vec3::operator +(const vec3 &v) const
{
    return vec3(x + v.x, y + v.y, z + v.z);
}

inline vec3 vec3::operator -(const vec3 &v) const
{
    return vec3(x - v.x, y - v.y, z - v.z);
}

inline vec3 vec3::operator -() const
{
    return vec3(-x, -y, -z);
}

inline vec3 vec3::operator *=(double k)
{
    x *= k; y *= k; z *= k;
    return *this;
}

inline vec3 vec3::operator *(double k) const
{
    return vec3(x * k, y * k, z * k);
}

inline double vec3::lengthSquared() const
{
    return x * x + y * y + z * z;
}

inline double vec3::length() const
{
    return std::sqrt(x * x + y * y + z * z);
}

inline double dot(const vec3 &u, const vec3 &v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

inline vec3 cross(const vec3 &u, const vec3 &v)
{
	return vec3(u.y * v.z - v.y * u.z
	          , v.x * u.z - u.x * v.z
	          , u.x * v.y - v.x * u.y);
}

inline vec3 operator *(double k, const vec3 &v)
{
    return vec3(k * v.x
	          , k * v.y
	          , k * v.z);
}

inline std::ostream &operator <<(std::ostream &out, const vec3 &v)
{
    return out << '(' << v.x << ", " << v.y << ", " << v.z << ')';
}

#endif
