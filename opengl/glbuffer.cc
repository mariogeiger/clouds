#include "glbuffer.hh"

GLBuffer::GLBuffer(GLenum target) :
	m_id(0),
	m_target(target)
{
}

GLBuffer::~GLBuffer()
{
	destroy();
}

bool GLBuffer::create()
{
	destroy();
	glGenBuffers(1, &m_id);
	return m_id != 0;
}

void GLBuffer::destroy()
{
	if (m_id != 0) {
		glDeleteBuffers(1, &m_id);
		m_id = 0;
	}
}

void GLBuffer::bind()
{
	glBindBuffer(m_target, m_id);
}

void GLBuffer::release()
{
	glBindBuffer(m_target, 0);
}

void GLBuffer::allocate(const void* data, int count, GLenum usage)
{
	glBufferData(m_target, count, data, usage);
}

GLVertexArray::GLVertexArray() :
	m_id(0)
{
}

GLVertexArray::~GLVertexArray()
{
	destroy();
}

bool GLVertexArray::create()
{
	destroy();
	glGenVertexArrays(1, &m_id);
	return m_id != 0;
}

void GLVertexArray::destroy()
{
	if (m_id != 0) {
		glDeleteVertexArrays(1, &m_id);
		m_id = 0;
	}
}

void GLVertexArray::bind()
{
	glBindVertexArray(m_id);
}

void GLVertexArray::release()
{
	glBindVertexArray(0);
}
