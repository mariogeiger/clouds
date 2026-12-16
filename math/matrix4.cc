#include "matrix4.hh"
#include <cmath>

Matrix4 Matrix4::scale(float x, float y, float z)
{
	Matrix4 sca;
	sca.m[0][0] = x;
	sca.m[1][1] = y;
	sca.m[2][2] = z;
	return sca;
}

Matrix4 Matrix4::translate(float x, float y, float z)
{
	 Matrix4 tra;
	 tra.m[3][0] = x;
	 tra.m[3][1] = y;
	 tra.m[3][2] = z;
	 return tra;
}

Matrix4 Matrix4::rotate(float angle, float x, float y, float z)
{
	// http://fr.wikipedia.org/wiki/Matrice_de_rotation#Matrices_de_rotation_dans_le_cas_g.C3.A9n.C3.A9ral
	float a = angle * M_PI / 180.0;
	float c = cosf(a);
	float s = sinf(a);
	double len = double(x) * double(x) +
	             double(y) * double(y) +
	             double(z) * double(z);
    if (len != 1.0 && len != 0.0) {
		len = sqrt(len);
		x = float(double(x) / len);
		y = float(double(y) / len);
		z = float(double(z) / len);
	}
	float ic = 1.0f - c;
	Matrix4 rot;
	rot.m[0][0] = x * x * ic + c;
	rot.m[1][0] = x * y * ic - z * s;
	rot.m[2][0] = x * z * ic + y * s;

	rot.m[0][1] = y * x * ic + z * s;
	rot.m[1][1] = y * y * ic + c;
	rot.m[2][1] = y * z * ic - x * s;

	rot.m[0][2] = x * z * ic - y * s;
	rot.m[1][2] = y * z * ic + x * s;
	rot.m[2][2] = z * z * ic + c;

	return rot;
}

Matrix4 Matrix4::perspective(float fovy, float aspect, float zNear, float zFar)
{
	const float f = 1.0 / std::tan(fovy * M_PI / 360.0);
	Matrix4 per;
	per.m[0][0] = f / aspect;
	per.m[1][1] = f;
	per.m[2][2] = (zFar + zNear) / (zNear - zFar);
	per.m[3][2] = 2.0f * zFar * zNear / (zNear - zFar);
	per.m[2][3] = -1.0f;
	per.m[3][3] = 0.0f;
	return per;
}

Matrix4 Matrix4::lookAt(const Vec3f &eye, const Vec3f &center, const Vec3f &up)
{
	// the rows of the rotation are the camera axes in world coordinates
	const Vec3f f = (center - eye).normalized();
	const Vec3f s = cross(f, up).normalized();
	const Vec3f u = cross(s, f);
	Matrix4 view;
	view.m[0][0] =  s.x(); view.m[1][0] =  s.y(); view.m[2][0] =  s.z(); view.m[3][0] = -dot(s, eye);
	view.m[0][1] =  u.x(); view.m[1][1] =  u.y(); view.m[2][1] =  u.z(); view.m[3][1] = -dot(u, eye);
	view.m[0][2] = -f.x(); view.m[1][2] = -f.y(); view.m[2][2] = -f.z(); view.m[3][2] =  dot(f, eye);
	return view;
}

Matrix4 Matrix4::inverse() const
{
	// a[4 * column + row]; the adjugate of the transpose is the transpose of the adjugate,
	// so the same cofactor formulas hold in either storage order
	const float *a = data();
	float b[16];
	b[0]  =  a[5] * a[10] * a[15] - a[5] * a[11] * a[14] - a[9] * a[6] * a[15] + a[9] * a[7] * a[14] + a[13] * a[6] * a[11] - a[13] * a[7] * a[10];
	b[4]  = -a[4] * a[10] * a[15] + a[4] * a[11] * a[14] + a[8] * a[6] * a[15] - a[8] * a[7] * a[14] - a[12] * a[6] * a[11] + a[12] * a[7] * a[10];
	b[8]  =  a[4] * a[9]  * a[15] - a[4] * a[11] * a[13] - a[8] * a[5] * a[15] + a[8] * a[7] * a[13] + a[12] * a[5] * a[11] - a[12] * a[7] * a[9];
	b[12] = -a[4] * a[9]  * a[14] + a[4] * a[10] * a[13] + a[8] * a[5] * a[14] - a[8] * a[6] * a[13] - a[12] * a[5] * a[10] + a[12] * a[6] * a[9];
	b[1]  = -a[1] * a[10] * a[15] + a[1] * a[11] * a[14] + a[9] * a[2] * a[15] - a[9] * a[3] * a[14] - a[13] * a[2] * a[11] + a[13] * a[3] * a[10];
	b[5]  =  a[0] * a[10] * a[15] - a[0] * a[11] * a[14] - a[8] * a[2] * a[15] + a[8] * a[3] * a[14] + a[12] * a[2] * a[11] - a[12] * a[3] * a[10];
	b[9]  = -a[0] * a[9]  * a[15] + a[0] * a[11] * a[13] + a[8] * a[1] * a[15] - a[8] * a[3] * a[13] - a[12] * a[1] * a[11] + a[12] * a[3] * a[9];
	b[13] =  a[0] * a[9]  * a[14] - a[0] * a[10] * a[13] - a[8] * a[1] * a[14] + a[8] * a[2] * a[13] + a[12] * a[1] * a[10] - a[12] * a[2] * a[9];
	b[2]  =  a[1] * a[6]  * a[15] - a[1] * a[7]  * a[14] - a[5] * a[2] * a[15] + a[5] * a[3] * a[14] + a[13] * a[2] * a[7]  - a[13] * a[3] * a[6];
	b[6]  = -a[0] * a[6]  * a[15] + a[0] * a[7]  * a[14] + a[4] * a[2] * a[15] - a[4] * a[3] * a[14] - a[12] * a[2] * a[7]  + a[12] * a[3] * a[6];
	b[10] =  a[0] * a[5]  * a[15] - a[0] * a[7]  * a[13] - a[4] * a[1] * a[15] + a[4] * a[3] * a[13] + a[12] * a[1] * a[7]  - a[12] * a[3] * a[5];
	b[14] = -a[0] * a[5]  * a[14] + a[0] * a[6]  * a[13] + a[4] * a[1] * a[14] - a[4] * a[2] * a[13] - a[12] * a[1] * a[6]  + a[12] * a[2] * a[5];
	b[3]  = -a[1] * a[6]  * a[11] + a[1] * a[7]  * a[10] + a[5] * a[2] * a[11] - a[5] * a[3] * a[10] - a[9]  * a[2] * a[7]  + a[9]  * a[3] * a[6];
	b[7]  =  a[0] * a[6]  * a[11] - a[0] * a[7]  * a[10] - a[4] * a[2] * a[11] + a[4] * a[3] * a[10] + a[8]  * a[2] * a[7]  - a[8]  * a[3] * a[6];
	b[11] = -a[0] * a[5]  * a[11] + a[0] * a[7]  * a[9]  + a[4] * a[1] * a[11] - a[4] * a[3] * a[9]  - a[8]  * a[1] * a[7]  + a[8]  * a[3] * a[5];
	b[15] =  a[0] * a[5]  * a[10] - a[0] * a[6]  * a[9]  - a[4] * a[1] * a[10] + a[4] * a[2] * a[9]  + a[8]  * a[1] * a[6]  - a[8]  * a[2] * a[5];
	const float det = a[0] * b[0] + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
	Matrix4 inv;
	for (int i = 0; i < 16; ++i)
		inv.m[i / 4][i % 4] = b[i] / det;
	return inv;
}

Matrix4 &Matrix4::operator *=(const Matrix4 &other)
{
	float m0, m1, m2;
	m0 = m[0][0] * other.m[0][0]
	   + m[1][0] * other.m[0][1]
	   + m[2][0] * other.m[0][2]
	   + m[3][0] * other.m[0][3];
	m1 = m[0][0] * other.m[1][0]
	   + m[1][0] * other.m[1][1]
	   + m[2][0] * other.m[1][2]
	   + m[3][0] * other.m[1][3];
	m2 = m[0][0] * other.m[2][0]
	   + m[1][0] * other.m[2][1]
	   + m[2][0] * other.m[2][2]
	   + m[3][0] * other.m[2][3];
	m[3][0] = m[0][0] * other.m[3][0]
	        + m[1][0] * other.m[3][1]
	        + m[2][0] * other.m[3][2]
	        + m[3][0] * other.m[3][3];
	m[0][0] = m0;
	m[1][0] = m1;
	m[2][0] = m2;

	m0 = m[0][1] * other.m[0][0]
	   + m[1][1] * other.m[0][1]
	   + m[2][1] * other.m[0][2]
	   + m[3][1] * other.m[0][3];
	m1 = m[0][1] * other.m[1][0]
	   + m[1][1] * other.m[1][1]
	   + m[2][1] * other.m[1][2]
	   + m[3][1] * other.m[1][3];
	m2 = m[0][1] * other.m[2][0]
	   + m[1][1] * other.m[2][1]
	   + m[2][1] * other.m[2][2]
	   + m[3][1] * other.m[2][3];
	m[3][1] = m[0][1] * other.m[3][0]
	   + m[1][1] * other.m[3][1]
	   + m[2][1] * other.m[3][2]
	   + m[3][1] * other.m[3][3];
	m[0][1] = m0;
	m[1][1] = m1;
	m[2][1] = m2;

	m0 = m[0][2] * other.m[0][0]
	   + m[1][2] * other.m[0][1]
	   + m[2][2] * other.m[0][2]
	   + m[3][2] * other.m[0][3];
	m1 = m[0][2] * other.m[1][0]
	   + m[1][2] * other.m[1][1]
	   + m[2][2] * other.m[1][2]
	   + m[3][2] * other.m[1][3];
	m2 = m[0][2] * other.m[2][0]
	   + m[1][2] * other.m[2][1]
	   + m[2][2] * other.m[2][2]
	   + m[3][2] * other.m[2][3];
	m[3][2] = m[0][2] * other.m[3][0]
	        + m[1][2] * other.m[3][1]
	        + m[2][2] * other.m[3][2]
	        + m[3][2] * other.m[3][3];
	m[0][2] = m0;
	m[1][2] = m1;
	m[2][2] = m2;

	m0 = m[0][3] * other.m[0][0]
	   + m[1][3] * other.m[0][1]
	   + m[2][3] * other.m[0][2]
	   + m[3][3] * other.m[0][3];
	m1 = m[0][3] * other.m[1][0]
	   + m[1][3] * other.m[1][1]
	   + m[2][3] * other.m[1][2]
	   + m[3][3] * other.m[1][3];
	m2 = m[0][3] * other.m[2][0]
	   + m[1][3] * other.m[2][1]
	   + m[2][3] * other.m[2][2]
	   + m[3][3] * other.m[2][3];
	m[3][3] = m[0][3] * other.m[3][0]
	        + m[1][3] * other.m[3][1]
	        + m[2][3] * other.m[3][2]
	        + m[3][3] * other.m[3][3];
	m[0][3] = m0;
	m[1][3] = m1;
	m[2][3] = m2;
	return *this;
}
