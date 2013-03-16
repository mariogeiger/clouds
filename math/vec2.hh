#ifndef VEC2_H
#define VEC2_H
#include <iostream>
#include <cmath>

class vec2
{
public:
    // constructeurs
    vec2();
    vec2(double __x, double __y);
	
	// getters & setters
	double x() const;
	double y() const;
	double x(double __x);
	double y(double __y);

    // comparaison
    bool operator ==(const vec2 &v) const;
    bool operator !=(const vec2 &v) const;

    // addition et soustraction
    vec2 &operator +=(const vec2 &v);
    vec2 &operator -=(const vec2 &v);
    vec2 operator -() const;

    // produit scalaire
    double dot(const vec2 &v) const;

    // amplification
    vec2 operator *=(double k);

    // norme
    double lengthSquared() const;
    double length() const;

	friend vec2 operator +(vec2 u, const vec2 &v);
	friend vec2 operator -(vec2 u, const vec2 &v);
	friend vec2 operator *(vec2 u, double k);
	friend vec2 operator *(double k, vec2 v);
	friend std::ostream &operator <<(std::ostream &out, const vec2 &v); 
    
private:
	double _x, _y;
};

// implementation inline
inline vec2::vec2()
    : _x(0.0), _y(0.0)
{
}

inline vec2::vec2(double __x, double __y)
    : _x(__x), _y(__y)
{
}

inline double vec2::x() const
{
	return _x;
}

inline double vec2::y() const
{
	return _y;
}

inline double vec2::x(double __x)
{
	return _x = __x;
}

inline double vec2::y(double __y)
{
	return _y = __y;
}

inline bool vec2::operator ==(const vec2 &v) const
{
    return _x == v._x && _y == v._y;
}

inline bool vec2::operator !=(const vec2 &v) const
{
    return _x != v._x || _y != v._y;
}

inline vec2 &vec2::operator +=(const vec2 &v)
{
    _x += v._x; _y += v._y;
    return *this;
}

inline vec2 &vec2::operator -=(const vec2 &v)
{
    _x -= v._x; _y -= v._y;
    return *this;
}

inline vec2 vec2::operator -() const
{
    return vec2(-_x, -_y);
}

inline double vec2::dot(const vec2 &v) const
{
    return _x * v._x + _y * v._y;
}

inline vec2 vec2::operator *=(double k)
{
    _x *= k; _y *= k;
    return *this;
}

inline double vec2::lengthSquared() const
{
    return _x * _x + _y * _y;
}

inline double vec2::length() const
{
    return std::sqrt(lengthSquared());
}

inline vec2 operator +(vec2 u, const vec2 &v)
{
	return u += v;
}

inline vec2 operator -(vec2 u, const vec2 &v)
{
	return u -= v;
}

inline vec2 operator *(vec2 u, double k)
{
	return u *= k;
}

inline vec2 operator *(double k, vec2 v)
{
	return v *= k;
}

inline std::ostream &operator <<(std::ostream &out, const vec2 &v)
{
    return out << '(' << v._x << ", " << v._y << ')';
}

#endif // VEC2_H
