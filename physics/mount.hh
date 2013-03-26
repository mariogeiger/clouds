#ifndef __MOUNT__
#define __MOUNT__

class Mount {
	public :
		Mount(double x0, double y0, double H, double sigma_x, double sigma_y);
		double alt(double x, double y) const;
	private :
		double _x0;
		double _y0;
		double _H;
		double _sigma_x;
		double _sigma_y;
};

#endif
