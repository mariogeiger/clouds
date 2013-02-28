#ifndef _VECTEUR2D_
#define _VECTEUR2D_

class Vecteur2D {
	private:
		//attributs : les 2 composantes x et y
		double _x;
		double _y;
		
	public:
		//méthodes
		void affiche() const;
		bool compare(const Vecteur2D&) const;
		
		//méthodes "get"
		double x() const;
		double y() const;
		
		//méthodes "set"
		void x(double);
		void y(double);
		
		//Méthodes arithmétiques
		Vecteur2D addition(const Vecteur2D& autre) const;
		Vecteur2D soustraction(const Vecteur2D& autre) const;
};

#endif
