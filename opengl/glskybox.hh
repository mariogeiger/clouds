#ifndef _SKYBOX_
#define _SKYBOX_

#include <GL/glew.h>
#include <GL/gl.h>
#include "glshader.hh"

class GLSkybox {
public :
	GLSkybox();
	~GLSkybox();
	
	void loadTexture(int faceId, unsigned int size, const unsigned char *data);
	void init();
	void draw();

private :
	GLuint textures[6];
	GLShader _program;
};

#endif
