#ifndef __GLPLANT_HH__
#define __GLPLANT_HH__

/* Dessine trois plans perpandiculaires texturés
 *              +
 *             /|
 *     +------+-------+
 *     |     /|       |
 *     |    + |       |-+
 *     |    | |       |/
 *     +----| +-------+
 *    /     |/       /|
 *   +------+-------+ |
 *     |    | |       |
 *     +----| +-------+
 *          |/ ^   
 *          +   \
 *               +------ origine (0,0,0)
 */

#include "glshader.hh"
#include "glbuffer.hh"

class GLPlant
{
public:
	GLPlant();
	~GLPlant();
	
	void init();
	void draw(GLuint sideview, GLuint topview);
private:
	//GLShader m_program;
	GLBuffer m_vbo;
};

#endif
