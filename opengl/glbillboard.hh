#ifndef __GLBILLBOARD_HH__
#define __GLBILLBOARD_HH__

#include "vec3.hh"
#include "glshader.hh"
#include "glbuffer.hh"
#include <vector>

class GLBillBoards;

// représante un billboard (carré texturé toujours face à la caméra)
class GLBillBoard
{
public:
	GLBillBoard(float x, float y, float z, float opacity);

	inline float cx() const { return m_center.x(); }
	inline float cy() const { return m_center.y(); }
	inline float cz() const { return m_center.z(); }
	inline float opacity() const { return m_opacity; }
private:
	Vec3f m_center;
	float m_opacity;
};

// dessine tous les billboards en un seul appel, une instance par billboard
class GLBillBoards
{
public:
	GLBillBoards();
	~GLBillBoards();

	void init(float width, float height);
	void draw(const Matrix4 &projection, const Matrix4 &modelview);

	void clear();
	void addBillBoard(const GLBillBoard& bb);

private:
	GLVertexArray m_vao;
	GLBuffer m_vbo;
	GLBuffer m_instances;
	std::vector<GLBillBoard> m_billboards;
	bool m_uploaded;
	GLShader m_program;
	GLuint m_tex0;
};

#endif
