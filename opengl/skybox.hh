#ifndef _SKYBOX_
#define _SKYBOX_

#include <GL/glew.h>
#include <GL/gl.h>
#include "shader.hh"

class Skybox {
public :
	Skybox();
	~Skybox();
	
	void loadTexture(int faceId, unsigned int size, const unsigned char *data);
	void init();
	void draw();

private :
	GLuint textures[6];
	Shader _program;
};

#endif
