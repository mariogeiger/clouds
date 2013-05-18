#ifndef __GLBUFFER_HH__
#define __GLBUFFER_HH__
#include <GL/glew.h>

class GLBuffer
{
public:
	explicit GLBuffer(GLenum target = GL_ARRAY_BUFFER_ARB);
	GLBuffer(const GLBuffer&) = delete;
	GLBuffer& operator =(GLBuffer) = delete;
	
	bool create();
	void destroy();
	void bind();
	void release();
	void allocate(const void* data, int count);
private:
	GLuint m_id;
	GLenum m_target;
};

#define BUFFER_OFFSET(i) ((char*)NULL + (i))

#endif
