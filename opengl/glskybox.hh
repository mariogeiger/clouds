#ifndef _SKYBOX_
#define _SKYBOX_

#include "glshader.hh"
#include "glbuffer.hh"

// cette classe dessine un skybox avec opengl
// à l'aide d'un cube 2x2x2 centré à l'origine sans écrire de le tampon de profondeur (comme si cube de taille infini)
class GLSkybox {
public :
	GLSkybox();
	~GLSkybox();

	void init();
	// charge une image PNG ou JPEG sur la face faceId (0..5 : +X, -X, +Y, -Y, +Z, -Z)
	void loadTexture(int faceId, unsigned int size, const unsigned char *data);
	// seule la rotation de modelview compte : le ciel est à l'infini
	void draw(const Matrix4 &projection, const Matrix4 &modelview);

private :
	GLuint m_texture;
	GLShader m_program;
	GLVertexArray m_vao;
	GLBuffer m_vbo;
	GLBuffer m_ibo;
};

#endif
