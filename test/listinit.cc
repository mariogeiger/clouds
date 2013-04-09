#include <iostream>
#include <array>
#include <initializer_list>
using namespace std;

void foo(std::initializer_list<int> l)
{
	for (auto x:l)
		cout << x << " ";
}

class A {
	public:
	virtual int f(int) = 0;
};

int main()
{
	foo({2, 2, 1});
}
