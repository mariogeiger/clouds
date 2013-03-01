#ifndef VEC2_H
#define VEC2_H
#include <iostream>
#include <cmath>

class vec2
{
public:
    // attributs publics (aucune raison de les avoir prives)
    double x, y;

    // constructeurs
    vec2();
    vec2(double _x, double _y);

    // comparaison
    bool operator ==(const vec2 &v) const;
    bool operator !=(const vec2 &v) const;

    // addition et soustraction
    vec2 &operator +=(const vec2 &v);
    vec2 &operator -=(const vec2 &v);
    vec2 operator +(const vec2 &v) const; // a + b   <=>  a.operator +(b)
    vec2 operator -(const vec2 &v) const;
    vec2 operator -() const;

    // produit scalaire
    double operator *(const vec2 &v) const;

    // emplification
    vec2 operator *=(double k);
    vec2 operator *(double k) const;

    // norme
    double lengthSquared() const;
    double length() const;
};

vec2 operator *(double k, const vec2 &v);
std::ostream &operator <<(std::ostream &out, const vec2 &v); // cout << "a" << "b"   <=>    cout.operator <<("a").operator <<("b")

// implementation inline
vec2::vec2()
    : x(0.0), y(0.0)
{
}

vec2::vec2(double _x, double _y)
    : x(_x), y(_y)
{
}

bool vec2::operator ==(const vec2 &v) const
{
    return x == v.x && y == v.y;
}

bool vec2::operator !=(const vec2 &v) const
{
    return x != v.x || y != v.y;
}

vec2 &vec2::operator +=(const vec2 &v)
{
    x += v.x; y += v.y;
    return *this;
}

vec2 &vec2::operator -=(const vec2 &v)
{
    x -= v.x; y -= v.y;
    return *this;
}

vec2 vec2::operator +(const vec2 &v) const
{
    return vec2(x + v.x, y + v.y);
}

vec2 vec2::operator -(const vec2 &v) const
{
    return vec2(x - v.x, y - v.y);
}

vec2 vec2::operator -() const
{
    return vec2(-x, -y);
}

double vec2::operator *(const vec2 &v) const
{
    return x * v.x + y * v.y;
}

vec2 vec2::operator *=(double k)
{
    x *= k; y *= k;
    return *this;
}

vec2 vec2::operator *(double k) const
{
    return vec2(x * k, y * k);
}

double vec2::lengthSquared() const
{
    return x * x + y * y;
}

double vec2::length() const
{
    return std::sqrt(x * x + y * y);
}

vec2 operator *(double k, const vec2 &v)
{
    return vec2(k * v.x, k * v.y);
}

std::ostream &operator <<(std::ostream &out, const vec2 &v)
{
    return out << '(' << v.x << ", " << v.y << ')';
}

#endif // VEC2_H
