#ifndef __VEC2__
#define __VEC2__

class Vec2 {
	public:
		//Constructeurs
		Vec2(const double& x, const double& y);
		Vec2();
		Vec2(const Vec2& other);
		
		//Méthodes "get"
		double x() const;
		double y() const;
		
		//Opérateurs de comparaison //L'opérateur << est surchargé en externe, pour l'affichage.
		bool operator==(const Vec2& other) const;
		bool operator!=(const Vec2& other) const;
	private:
		//Attributs : composantes cartésiennes
		double _x;
		double _y;
		
				
};

#endif
