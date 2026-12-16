#ifndef __GLMOUNT_HH__
#define __GLMOUNT_HH__

#include "glbuffer.hh"
#include "glshader.hh"
#include "mount.hh"
#include "ground.hh"

// cette classe dessine une montagne avec opengl
class GLMount
{
public:
	GLMount();
	~GLMount();

	void init(const Mount& mount, const Ground& ground, float x, float y, int nx, int ny);
	void draw(const Matrix4 &modelviewProjection);
	void free();

private:
	GLShader m_prog;
	GLuint m_tex[3];
	GLVertexArray m_vao;
	GLBuffer m_vbo;
	GLBuffer m_ibo;
	int m_count;
};

#endif
