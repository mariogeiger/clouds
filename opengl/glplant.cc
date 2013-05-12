#include "glplant.hh"
#include <wx/mstream.h>
#include "gltexture.hh"	

GLPlant::GLPlant()
{
}

GLPlant::~GLPlant()
{
	glDeleteTextures(1, &m_tex);
}

void GLPlant::init(unsigned int size, const unsigned char *data, float width, float height)
{
	glGenTextures(1, &m_tex);
	glBindTexture(GL_TEXTURE_2D, m_tex);
	wxMemoryInputStream input(data, size);
	GLTexture::loadTexture(input, GL_TEXTURE_2D, GLTexture::LinearFiltering | GLTexture::Mipmap | GLTexture::InvertedY);
	
	m_width = width;
	m_height = height;
}

void GLPlant::draw()
{
	glEnable(GL_CULL_FACE);
	glEnable(GL_TEXTURE_2D);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, m_tex);

	glDepthMask(GL_FALSE);
	glBegin(GL_QUADS);
	glTexCoord2f(0.0, 0.0);	glVertex3f(-m_width, 0.0, 0.0);
	glTexCoord2f(1.0, 0.0);	glVertex3f(m_width, 0.0, 0.0);
	glTexCoord2f(1.0, 1.0);	glVertex3f(m_width, 0.0, m_height);
	glTexCoord2f(0.0, 1.0);	glVertex3f(-m_width, 0.0, m_height);

	glTexCoord2f(1.0, 0.0);	glVertex3f(m_width, 0.0, 0.0);
	glTexCoord2f(0.0, 0.0);	glVertex3f(-m_width, 0.0, 0.0);
	glTexCoord2f(0.0, 1.0);	glVertex3f(-m_width, 0.0, m_height);
	glTexCoord2f(1.0, 1.0);	glVertex3f(m_width, 0.0, m_height);


	glTexCoord2f(0.0, 0.0);	glVertex3f(0.0, -m_width, 0.0);
	glTexCoord2f(1.0, 0.0);	glVertex3f(0.0, m_width, 0.0);
	glTexCoord2f(1.0, 1.0);	glVertex3f(0.0, m_width, m_height);
	glTexCoord2f(0.0, 1.0);	glVertex3f(0.0, -m_width, m_height);

	glTexCoord2f(1.0, 0.0);	glVertex3f(0.0, m_width, 0.0);
	glTexCoord2f(0.0, 0.0);	glVertex3f(0.0, -m_width, 0.0);
	glTexCoord2f(0.0, 1.0);	glVertex3f(0.0, -m_width, m_height);
	glTexCoord2f(1.0, 1.0);	glVertex3f(0.0, m_width, m_height);
	glEnd();
	glDepthMask(GL_TRUE);
}
