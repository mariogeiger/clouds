#ifndef __MATRIX4__
#define __MATRIX4__

#include "vec3.hh"

class Matrix4 {
public:
	Matrix4();
	void scale(GLfloat x, GLfloat y, GLfloat z);
	void translate(GLfloat x, GLfloat y, GLfloat z);
	void rotate(GLfloat angle, GLfloat x, GLfloat y, GLfloat z);
	GLfloat &operator ()(int i, int j);
	GLfloat operator ()(int i, int j) const;
	const vec3 operator *(const vec3 &v) const;
	Matrix4 &operator *=(const Matrix4 &b);
	const GLfloat *data() const;

private:
	GLfloat m[4][4];
	// m[0] : 1st column
	// m[1] : 2nd column
	// ...
};

inline const Matrix4 operator *(Matrix4 a, const Matrix4 &b) {
	return a *= b;
}

inline Matrix4::Matrix4() 
{
	m[0][0] = 1.0; m[1][0] = 0.0; m[2][0] = 0.0; m[3][0] = 0.0;
	m[0][1] = 0.0; m[1][1] = 1.0; m[2][1] = 0.0; m[3][1] = 0.0;
	m[0][2] = 0.0; m[1][2] = 0.0; m[2][2] = 1.0; m[3][2] = 0.0;
	m[0][3] = 0.0; m[1][3] = 0.0; m[2][3] = 0.0; m[3][3] = 1.0;
}

inline GLfloat &Matrix4::operator ()(int i, int j)
{
	return m[j][i];
}

inline GLfloat Matrix4::operator ()(int i, int j) const
{
	return m[j][i];
}

inline const vec3 Matrix4::operator *(const vec3 &v) const
{
	return vec3(m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z + m[3][0]
	          , m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z + m[3][1]
	          , m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z + m[3][2]);
}

inline const GLfloat *Matrix4::data() const
{
	return *m;
}

#endif
