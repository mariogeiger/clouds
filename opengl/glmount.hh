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
	void init(const Mount& mount, float radius, int division, float centerX, float centerY);
	void draw();
private:
	void addTriangle(const Mount& mount, std::vector<Vec3f> &vertices, float x, float y, float c);

	GLShader *_prog;
	GLuint _tex1, _tex2;

	GLBuffer m_vbo;
	int m_count;
};

#endif
