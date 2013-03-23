#include <iostream>

using namespace std;

class A {
public:
	void affiche() { cout << "Je suis un A" << endl; }
};

class B : public A {
public:
	void affiche() { cout << "Je suis un B" << endl; }
};

int main()
{
	B b;
	b.affiche();
	A *a = &b;
	a->affiche();
	return 0;
}
