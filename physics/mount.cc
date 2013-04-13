#include "mount.hh"

void Mount::draw(std::ostream& out) const
{
	for (int i = 0; i < 30; ++i) {
		for (int j = 0; j < 30; ++j) {
			out << i << ' ' << j << ' ' << alt(i,j) << std::endl;
		}
		out << std::endl;
	}
//	out << alt(0.0, 0.0);
}
