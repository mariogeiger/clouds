#include "glplant.hh"
#include <wx/mstream.h>
#include "gltexture.hh"	

static const GLchar *vsrc = GLSL(120,
//varying vec3 n;
//varying vec3 p;
void main(void) 
{
	gl_TexCoord[0] = gl_MultiTexCoord0;
	gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
	//n = gl_NormalMatrix * gl_Normal;
	//p = gl_Position.xyz;
}	
);

static const GLchar *fsrc = GLSL(120,
//varying vec3 n;
//varying vec3 p;
uniform sampler2D tex;
void main(void)
{
	//if (abs(dot(normalize(p), n)) < 0.2) discard;
	vec4 tx = texture2D(tex, gl_TexCoord[0].st);
	if (tx.a < 0.5) discard;
	gl_FragColor = tx;
}
);

GLPlant::GLPlant()
{
}

GLPlant::~GLPlant()
{
	glDeleteTextures(2, m_tex);
}

void GLPlant::init(unsigned int size, const unsigned char *data, unsigned int size_top, const unsigned char *data_top, float width, float height)
{
	m_program.init();
	m_program.addVertexSourceCode(vsrc);
	m_program.addFragmentSourceCode(fsrc);
	m_program.link();
	m_program.bind();
	m_program.setUniformValue("tex", 0);
	m_program.release();

	glGenTextures(2, m_tex);
	{
		glBindTexture(GL_TEXTURE_2D, m_tex[0]);
		wxMemoryInputStream input(data, size);
		GLTexture::loadTexture(input, GL_TEXTURE_2D, GLTexture::LinearFiltering | GLTexture::Mipmap | GLTexture::InvertedY);
	}
	{
		glBindTexture(GL_TEXTURE_2D, m_tex[1]);
		wxMemoryInputStream input(data_top, size_top);
		GLTexture::loadTexture(input, GL_TEXTURE_2D, GLTexture::LinearFiltering | GLTexture::Mipmap | GLTexture::InvertedY);
	}
	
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

	m_program.bind();

	//glDepthMask(GL_FALSE);
	glBindTexture(GL_TEXTURE_2D, m_tex[0]);
	render();
	glBindTexture(GL_TEXTURE_2D, m_tex[1]);
	render_top();
	//glDepthMask(GL_TRUE);
	/*
	glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
	glBindTexture(GL_TEXTURE_2D, m_tex[0]);
	render();
	glBindTexture(GL_TEXTURE_2D, m_tex[1]);
	render_top();
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	*/
	m_program.release();
}

void GLPlant::render()
{
	glBegin(GL_QUADS);
	glNormal3f(0.0, -1.0, 0.0);
	glTexCoord2f(0.0, 0.0);	glVertex3f(-m_width, 0.0, 0.0);
	glTexCoord2f(1.0, 0.0);	glVertex3f(m_width, 0.0, 0.0);
	glTexCoord2f(1.0, 1.0);	glVertex3f(m_width, 0.0, 2.0*m_height);
	glTexCoord2f(0.0, 1.0);	glVertex3f(-m_width, 0.0, 2.0*m_height);

	glNormal3f(0.0, 1.0, 0.0);
	glTexCoord2f(1.0, 0.0);	glVertex3f(m_width, 0.0, 0.0);
	glTexCoord2f(0.0, 0.0);	glVertex3f(-m_width, 0.0, 0.0);
	glTexCoord2f(0.0, 1.0);	glVertex3f(-m_width, 0.0, 2.0*m_height);
	glTexCoord2f(1.0, 1.0);	glVertex3f(m_width, 0.0, 2.0*m_height);


	glNormal3f(-1.0, 0.0, 0.0);
	glTexCoord2f(0.0, 0.0);	glVertex3f(0.0, -m_width, 0.0);
	glTexCoord2f(1.0, 0.0);	glVertex3f(0.0, m_width, 0.0);
	glTexCoord2f(1.0, 1.0);	glVertex3f(0.0, m_width, 2.0*m_height);
	glTexCoord2f(0.0, 1.0);	glVertex3f(0.0, -m_width, 2.0*m_height);

	glNormal3f(1.0, 0.0, 0.0);
	glTexCoord2f(1.0, 0.0);	glVertex3f(0.0, m_width, 0.0);
	glTexCoord2f(0.0, 0.0);	glVertex3f(0.0, -m_width, 0.0);
	glTexCoord2f(0.0, 1.0);	glVertex3f(0.0, -m_width, 2.0*m_height);
	glTexCoord2f(1.0, 1.0);	glVertex3f(0.0, m_width, 2.0*m_height);
	glEnd();
}

void GLPlant::render_top()
{
	glBegin(GL_QUADS);
	glNormal3f(0.0, 0.0, 1.0);
	glTexCoord2f(0.0, 0.0);	glVertex3f(-m_width, -m_width, m_height);
	glTexCoord2f(1.0, 0.0);	glVertex3f(m_width, -m_width, m_height);
	glTexCoord2f(1.0, 1.0);	glVertex3f(m_width, m_width, m_height);
	glTexCoord2f(0.0, 1.0);	glVertex3f(-m_width, m_width, m_height);
	glEnd();
}
