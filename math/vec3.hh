#ifndef __VEC3__
#define __VEC3__

#include <GL/gl.h>
#include <iostream>
#include <cmath>

/* 
 * 3D vector for OpenGL using implicit data sharing to maximize resource usage and minimize copying.
 */
class vec3
{
public:
	GLfloat x, y, z;

    // constructeurs
    vec3();
    vec3(GLfloat _x, GLfloat _y, GLfloat _z);

    // comparaison
    bool operator ==(const vec3 &v) const;
    bool operator !=(const vec3 &v) const;

    // addition et soustraction
    vec3 &operator +=(const vec3 &v);
    vec3 &operator -=(const vec3 &v);
    vec3 operator -() const;

    // amplification
    vec3 &operator *=(GLfloat k);

    // norme
    GLfloat lengthSquared() const;
    GLfloat length() const;

	// produit scalaire
	friend GLfloat dot(const vec3 &u, const vec3 &v);

	// produit vectoriel
	friend vec3 cross(const vec3 &u, const vec3 &v);

	// addition et soustraction
	friend vec3 operator +(vec3 u, const vec3 &v);
	friend vec3 operator -(vec3 u, const vec3 &v);

	// amplification par un scalaire
	friend vec3 operator *(vec3 u, GLfloat k);
	friend vec3 operator *(GLfloat k, vec3 v);

	// surcharge pour cout << 
	friend std::ostream &operator <<(std::ostream &out, const vec3 &v);
};

// implementation inline
inline vec3::vec3()
    : x(0.0), y(0.0), z(0.0)
{
}

inline vec3::vec3(GLfloat _x, GLfloat _y, GLfloat _z)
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

inline vec3 vec3::operator -() const
{
    return vec3(-x, -y, -z);
}

inline vec3 &vec3::operator *=(GLfloat k)
{
    x *= k; y *= k; z *= k;
    return *this;
}

inline GLfloat vec3::lengthSquared() const
{
    return x * x + y * y + z * z;
}

inline GLfloat vec3::length() const
{
    return std::sqrt(x * x + y * y + z * z);
}

inline GLfloat dot(const vec3 &u, const vec3 &v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

inline vec3 cross(const vec3 &u, const vec3 &v)
{
	return vec3(u.y * v.z - v.y * u.z
	          , v.x * u.z - u.x * v.z
	          , u.x * v.y - v.x * u.y);
}

inline vec3 operator +(vec3 u, const vec3 &v)
{
	return u += v;
}

inline vec3 operator -(vec3 u, const vec3 &v)
{
	return u -= v;
}

inline vec3 operator *(vec3 u, GLfloat k)
{
	return u *= k;
}

inline vec3 operator *(GLfloat k, vec3 v)
{
	return v *= k;
}

inline std::ostream &operator <<(std::ostream &out, const vec3 &v)
{
    return out << '(' << v.x << ", " << v.y << ", " << v.z << ')';
}

#endif
