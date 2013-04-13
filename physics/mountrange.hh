#ifndef __MOUNTRANGE_HH__
#define __MOUNTRANGE_HH__

#include "mount.hh"
#include <list>

class MountRange : public Mount
{
public:
	MountRange();
	MountRange(MountRange&& mr);
	MountRange(const MountRange& mr);
	~MountRange();
	MountRange& operator= (MountRange mr);
	void addMount(const Mount& m);
	double alt(double x, double y) const override;
	MountRange* copy() const override;

private:
	std::list<Mount*> _ms;
};

#endif

