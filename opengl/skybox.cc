#include "skybox.hh"

Skybox::Skybox() {
	glGenTextures(6, textures);
}
Skybox::~Skybox() {
	glDeleteTextures(6, textures);
}

void Skybox::loadTexture(int faceId, GLsizei width, GLsizei height, const GLvoid* pixels) {
	glBindTexture(GL_TEXTURE_CUBE_MAP_POSITIVE_X + faceId, textures[faceId]);
	glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + faceId, 0, GL_RGB8, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels);
}
void Skybox::draw() {
	glEnable(GL_TEXTURE_CUBE_MAP);
	glActiveTexture(GL_TEXTURE0);
	
	static const GLfloat vertices[72] = {
	
	// -Z
	
	-1.0, +1.0, -1.0,
	
	-1.0, -1.0, -1.0,
	
	+1.0, -1.0, -1.0,
	
	+1.0, +1.0, -1.0,
	
	
	// -X
	
	-1.0, +1.0, +1.0,
	
	-1.0, -1.0, +1.0,
	
	-1.0, -1.0, -1.0,
	
	-1.0, +1.0, -1.0,
	
	
	// +Z
	
	+1.0, +1.0, +1.0,
	
	+1.0, -1.0, +1.0,
	
	-1.0, -1.0, +1.0,
	
	-1.0, +1.0, +1.0,
	
	
	// +X
	
	+1.0, +1.0, -1.0,
	
	+1.0, -1.0, -1.0,
	
	+1.0, -1.0, +1.0,
	
	+1.0, +1.0, +1.0,
	
	
	// -Y
	
	-1.0, -1.0, -1.0,
	
	-1.0, -1.0, +1.0,
	
	+1.0, -1.0, +1.0,
	
	+1.0, -1.0, -1.0,
	
	
	// +Y
	
	+1.0, +1.0, -1.0,
	
	+1.0, +1.0, +1.0,
	
	-1.0, +1.0, +1.0,
	
	-1.0, +1.0, -1.0

    };
    
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, vertices);
    glClientActiveTexture(GL_TEXTURE0);
    glTexCoordPointer(3, GL_FLOAT, 0, vertices);
    glDrawArrays(GL_QUADS, 0, 24);
    glDisableClientState(GL_VERTEX_ARRAY);
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
}
