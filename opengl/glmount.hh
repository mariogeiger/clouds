#ifndef __GLMOUNT_HH__
#define __GLMOUNT_HH__

#include <vector>
#include "vec3.hh"
#include "glbuffer.hh"
#include "glshader.hh"
#include "mount.hh"

class GLMount
{
public:
	GLMount();
	~GLMount();
	void init(const Mount& mount, float x, float y, int nx, int ny);
	void draw();
private:
	void addVertex(std::vector<float>& vs, const Mount& m, float x, float y);
	GLShader m_prog;
	GLuint m_tex[3];

	GLBuffer m_vboRO;
	GLBuffer m_vboRW;
	GLBuffer m_ibo;
	int m_count;
};

#endif
