#include "mountrange.hh"

MountRange::MountRange()
{
}

MountRange::MountRange(MountRange&& mr)
{
	_ms = mr._ms;
	mr._ms.clear();
}

MountRange::MountRange(const MountRange& mr)
{
	for (auto k : mr._ms)
		_ms.push_back(k->copy());
}

MountRange::~MountRange()
{
	for (auto m : _ms)
		delete m;
}

MountRange& MountRange::operator= (MountRange mr)
{
	std::swap(_ms, mr._ms);
	return *this;
}

void MountRange::addMount(const Mount& m)
{
	_ms.push_back(m.copy());
}

double MountRange::alt(double x, double y) const 
{
	double a = 0.0;
	for (auto k : _ms)
		a = std::max(a, k->alt(x, y));
	return a;
}

MountRange* MountRange::copy() const 
{
	return new MountRange(*this);
}
