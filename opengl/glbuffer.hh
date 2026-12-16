#ifndef __GLBUFFER_HH__
#define __GLBUFFER_HH__

#include "gl.hh"

// petit wrap des buffers de opengl
class GLBuffer
{
public:
	explicit GLBuffer(GLenum target);
	GLBuffer(const GLBuffer&) = delete;
	GLBuffer& operator =(const GLBuffer&) = delete;
	~GLBuffer();

	bool create();
	void destroy();
	void bind();
	void release();
	// copie count octets ; usage vaut GL_DYNAMIC_DRAW pour des données réécrites à chaque image
	void allocate(const void* data, int count, GLenum usage = GL_STATIC_DRAW);
private:
	GLuint m_id;
	GLenum m_target;
};

// l'état des attributs de sommets : quels buffers alimentent quels attributs
class GLVertexArray
{
public:
	GLVertexArray();
	GLVertexArray(const GLVertexArray&) = delete;
	GLVertexArray& operator =(const GLVertexArray&) = delete;
	~GLVertexArray();

	bool create();
	void destroy();
	void bind();
	void release();
private:
	GLuint m_id;
};

#define BUFFER_OFFSET(i) (reinterpret_cast<const void*>(static_cast<GLintptr>(i)))

#endif
