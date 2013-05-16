#include <iostream>
#include <iomanip>
#include <string>
#include <map>
#include <cmath>

#include "random.hh"

using namespace std;

int main()
{
	rdm::Normal dis(5, 2);
	
	std::map<int, int> hist;
	for(int n=0; n<10000; ++n) {
		++hist[std::round(rdm::normal(0,2))];
	}
	for(auto p : hist) {
		std::cout << std::fixed << std::setprecision(1) << std::setw(2)
				  << p.first << ' ' << std::string(p.second/200, '*') << '\n';
	}
	return 0;
}
