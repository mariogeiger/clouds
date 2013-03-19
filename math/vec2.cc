#include "vec2.hh"
#include <iostream>
#include <cmath>
using namespace std;

Vec2::Vec2(const double& x, const double& y) : _x(x), _y(y) {}

Vec2::Vec2() : _x(0.0), _y(0.0) {}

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

Vec2& Vec2::operator+=(const Vec2& other) {
	_x += other._x;
	_y += other._y;
	return *this;
}
Vec2 Vec2::operator+(const Vec2& other) const {
	return Vec2(*this) += other;

}
Vec2 Vec2::operator-() const {
	return Vec2(-_x, -_y);
}
Vec2& Vec2::operator-=(const Vec2& other) {
	return *this += -other;
}
Vec2 Vec2::operator-(const Vec2& other) const {
	return Vec2(*this) -= other;
}
Vec2& Vec2::operator*=(const double& nb) {
	_x *= nb;
	_y *= nb;
	return *this;
}
Vec2 Vec2::operator*(const double& nb) const {
	return Vec2(*this) *= nb;
}
Vec2 operator*=(const double& nb, Vec2& v) {
	return v *= nb;
}
Vec2 operator*(const double& nb, const Vec2& v) {
	return v * nb;
}
double Vec2::operator*(const Vec2& other) const {
	return _x*other._x + _y*other._y;
}
double Vec2::square_norm() const {
	return *this * *this;
}
double Vec2::norm() const {
	return sqrt(square_norm());
}
void Vec2::operator=(const Vec2& other) {
	_x = other._x;
	_y = other._y;
}

ostream& operator<<(ostream& out, const Vec2& v) {
	out << "(" << v.x() << " " << v.y() << ")";
	return out;
}
