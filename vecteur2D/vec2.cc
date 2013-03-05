#include "vec2.hh"
#include <iostream>
using namespace std;

Vec2::Vec2(const double& x, const double& y) : _x(x), _y(y) {}

Vec2::Vec2() : Vec2(0.0, 0.0) {}

Vec2::Vec2(const Vec2& other) : _x(other._x), _y(other._y) {}

double Vec2::x() const {
	return _x;
}
double Vec2::y() const {
	return _y;
}
bool Vec2::operator==(const Vec2& other) const {
	return (_x == other._x) && (_y == other._y);
}
bool Vec2::operator!=(const Vec2& other) const {
	return !(*this==other);
}

ostream& operator<<(ostream& stream, const Vec2& v) {
	stream << "(" << v.x() << " " << v.y() << ")";
	return stream;
}
