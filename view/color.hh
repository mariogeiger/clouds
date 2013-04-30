#ifndef __COLOR__
#define __COLOR__

#include <cmath>

//enum ColorName {}

class Color {
	public:
		Color(float a, float r, float g, float b);
		//Color(ColorName name) : 
		Color() : _a(0.0), _r(0.0), _g(0.0), _b(0.0) {}
		
		float a() const { return _a; }
		float r() const { return _r; }
		float g() const { return _g; }
		float b() const { return _b; }
		int aF() const { return floor(_a*255); }
		int rF() const { return floor(_r*255); }
		int gF() const { return floor(_g*255); }
		int bF() const { return floor(_b*255); }
		
		unsigned int rgb() const;
		
		void a(float __a);
		void r(float __r);
		void g(float __g);
		void b(float __b);
		
		bool isValid() const;
		Color validate() const;
		
		Color darker(int t = 150) const;
		Color lighter(int t = 150) const;
		
	private:
		//Attributs a,r,g,b ; trois nombres à virgule dans [0,1].
		float _a;
		float _r;
		float _g;
		float _b;
};

inline Color::Color(float a, float r, float g, float b) {
	if(a<0) _a = 0;
	else if(a>1) _a = 1;
	else _a = a;
	
	if(r<0) _r = 0;
	else if(r>1) _r = 1;
	else _r = r;
	
	if(g<0) _g = 0;
	else if(g>1) _g = 1;
	else _g = g;
	
	if(b<0) _b = 0;
	else if(b>1) _b = 1;
	else _b = b;
}

inline void Color::a(float __a) {
	if(__a<0) _a = 0;
	else if(__a>1) _a = 1;
	else _a = __a;
}
inline void Color::r(float __r) {	
	if(__r<0) _r = 0;
	else if(__r>1) _r = 1;
	else _r = __r;
}
inline void Color::g(float __g) {
	if(__g<0) _g = 0;
	else if(__g>1) _g = 1;
	else _g = __g;
}
inline void Color::b(float __b) {
	if(__b<0) _b = 0;
	else if(__b>1) _b = 1;
	else _b = __b;
}
inline unsigned int Color::rgb() const {
	return floor(255*_a)*pow(2,24) + floor(255*_r)*pow(2,16) + floor(255*_g)*pow(2,8) + floor(255*_b);
}

inline bool Color::isValid() const {
	return _a>=0 && _a<=1 && _r>=0 && _r<=1 && _g>=0 && _g<=1 && _b>=0 && _b<=1;
}

	//Remarque : dans les trois méthodes suivantes, c'est le constructeur qui s'asure de la validité des valeurs données pour a,r,g,b.
	
inline Color Color::validate() const {
	return Color(_a,_r,_g,_b);
}
inline Color Color::lighter(int t) const {
	return Color(_a+(1.-_a)*(t-100)/100., _r+(1.-_r)*(t-100)/100., _g+(1.-_g)*(t-100)/100., _b+(1.-_b)*(t-100)/100.);
}
inline Color Color::darker(int t) const {
	return Color(_a-_a*(t-100)/100., _r-_r*(t-100)/100., _g-_g*(t-100)/100., _b-_b*(t-100)/100.);
}

#endif
