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

#include "glshader.hh"

class GLPlant
{
public:
	GLPlant();
	~GLPlant();
	
	void init(unsigned int size, const unsigned char *data, unsigned int size_top, const unsigned char *data_top, float width, float height);
	void draw();
private:
	void render();
	void render_top();

	float m_width;
	float m_height;
	GLuint m_tex[2];
	GLShader m_program;
};

#endif
