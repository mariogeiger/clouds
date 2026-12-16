#include "matrix4.hh"
#include <cmath>
#include <iostream>
using namespace std;

// largest entry of |a * b - identity|
static float distanceToIdentity(const Matrix4 &a, const Matrix4 &b)
{
	const Matrix4 p = a * b;
	float d = 0.0;
	for (int i = 0; i < 4; ++i)
		for (int j = 0; j < 4; ++j)
			d = std::max(d, std::fabs(p(i, j) - (i == j ? 1.0f : 0.0f)));
	return d;
}

int main()
{
	const Matrix4 view = Matrix4::translate(1.0, -10.0, 3.0) * Matrix4::rotate(-90.0, 1.0, 0.0, 0.0) * Matrix4::rotate(30.0, 1.0, 2.0, 3.0);
	const Matrix4 general = Matrix4::perspective(75.0, 1.5, 0.01, 1000.0) * view * Matrix4::scale(2.0, 0.5, 3.0);

	const float e1 = distanceToIdentity(view, view.inverse());
	const float e2 = distanceToIdentity(view.inverse(), view);
	const float e3 = distanceToIdentity(general, general.inverse());
	cout << "view * view^-1 - 1 : " << e1 << endl;
	cout << "view^-1 * view - 1 : " << e2 << endl;
	cout << "general * general^-1 - 1 : " << e3 << endl;

	// gluPerspective maps the near plane to -1 and the far plane to +1
	const Matrix4 p = Matrix4::perspective(75.0, 1.5, 0.01, 1000.0);
	const float zn = (p(2, 2) * -0.01f + p(2, 3)) / (p(3, 2) * -0.01f);
	const float zf = (p(2, 2) * -1000.0f + p(2, 3)) / (p(3, 2) * -1000.0f);
	cout << "near -> " << zn << ", far -> " << zf << endl;

	// lookAt puts the eye at the origin and the center on the -z axis
	const Vec3f eye(20.0, -25.0, 18.0), center(20.0, 15.0, 6.0);
	const Matrix4 look = Matrix4::lookAt(eye, center, Vec3f(0.0, 0.0, 1.0));
	const Vec3f e = look * eye, c = look * center;
	cout << "lookAt: eye -> " << e << ", center -> " << c << endl;
	const bool ok4 = e.length() < 1e-4 && std::fabs(c.x()) < 1e-4 && std::fabs(c.y()) < 1e-4 && c.z() < 0.0f
	              && std::fabs(-c.z() - (center - eye).length()) < 1e-4;

	const bool ok = ok4 && e1 < 1e-5 && e2 < 1e-5 && e3 < 1e-3 && std::fabs(zn + 1.0f) < 1e-4 && std::fabs(zf - 1.0f) < 1e-4;
	cout << (ok ? "ok" : "FAILED") << endl;
	return ok ? 0 : 1;
}
