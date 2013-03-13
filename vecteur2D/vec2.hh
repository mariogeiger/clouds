#ifndef __VEC2__
#define __VEC2__

#include <iostream>

class Vec2 {
	public:
			//Constructeurs (dont par défaut, et de copie)
		Vec2(const double& x, const double& y);
		Vec2();
		Vec2(const Vec2& other);
		
			//Méthodes "get"
		double x() const;
		double y() const;
		
			//Opérateurs de comparaison et d'affectation
		bool operator==(const Vec2& other) const;
		bool operator!=(const Vec2& other) const;
		void operator=(const Vec2& other);
		
			//Opérateurs mathématiques
		Vec2& operator+=(const Vec2& other);
		Vec2 operator+(const Vec2& other) const;
		Vec2 operator-() const;
		Vec2& operator-=(const Vec2& other);
		Vec2 operator-(const Vec2& other) const;
		Vec2& operator*=(const double& nb);
		Vec2 operator*(const double& nb) const;
		double operator*(const Vec2& other) const;
		
			//Méthodes pour la norme et la norme carrée
		double norm() const;
		double square_norm() const;
		
	private:
			//Attributs : composantes cartésiennes
		double _x;
		double _y;	
};

			//L'opérateur << est surchargé en externe, pour l'affichage.
std::ostream& operator<<(std::ostream& out, const Vec2& v);
			//Opérateur de multiplication scalaire dans l'autre sens...
Vec2 operator*=(const double& nb, Vec2& v);
Vec2 operator*(const double& nb, const Vec2& v);

#endif
