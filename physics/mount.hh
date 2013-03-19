#ifndef __MOUNT__
#define __MOUNT__

class Mount {
	public :
		Mount(const double& x0, const double& y0, const double& H, const double& sigma_x, const double& sigma_y);
		double alt(const double& x, const double& y) const;
	private :
		double _x0;
		double _y0;
		double _H;
		double _sigma_x;
		double _sigma_y;
};

#endif
