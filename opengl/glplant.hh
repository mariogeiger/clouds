#ifndef __GLPLANT_HH__
#define __GLPLANT_HH__

/* Dessine deux plans perpandiculaires texturés
 *             +
 *            /|
 *     +-----+------+
 *     |    /|      |
 *     |   + |      |
 *     |   | |      |
 *     |   | |      |
 *     +---| +------+
 *         |/ ^   
 *         +   \
 *              +------ origine (0,0,0)
 */

#include <GL/gl.h>

class GLPlant
{
public:
	GLPlant();
	~GLPlant();
	
	void init(unsigned int size, const unsigned char *data, float width, float height);
	void draw();
private:
	float m_width;
	float m_height;
	GLuint m_tex;
};

#endif
