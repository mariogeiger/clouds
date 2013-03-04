#ifndef _SKYBOX_
#define _SKYBOX_

#include <GL/glew.h>
#include <GL/gl.h>


class Skybox {
	public :
		Skybox();
		~Skybox();
		
		void loadTexture(int faceId, GLsizei width, GLsizei height, const GLvoid* pixels);
		void draw();
	
	private :
		GLuint textures[6];
};

#endif
