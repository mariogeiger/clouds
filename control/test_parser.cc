#include "parser.hh"
#include "system.hh"
#include <iostream>
using namespace std;

int main()
{
	System s;
	
	Parser p(&s);
	if (!p.parse("example.xml"))
		return 1;
	
	cout << s << endl;
	s.init();
	
	//View v(&s);
	
	return 0;
}
