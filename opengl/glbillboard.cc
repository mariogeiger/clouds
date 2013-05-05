#include "glbillboard.hh"
#include "gltexture.hh"
#include "texground.hh"
#include <wx/mstream.h>
#include <algorithm>
#include <iostream>

static const GLchar *vsrc = GLSL(120,
uniform vec3 center;
void main(void) 
{
	gl_TexCoord[0] = gl_MultiTexCoord0;
	gl_Position = gl_ProjectionMatrix * gl_ModelViewMatrix * vec4(mat3(gl_ModelViewMatrixInverse) * vec3(gl_Vertex) + center, 1.0);
}
);

static const GLchar *fsrc = GLSL(120,
uniform sampler2D tex;
uniform float opacity;
void main(void)
{
	vec4 tx = texture2D(tex, gl_TexCoord[0].st);
	gl_FragColor = vec4(1.0, 1.0, 1.0, tx.x * opacity);
}
);

GLBillBoard::GLBillBoard(float x, float y, float z, float opacity) :
	m_center(x, y, z), m_opacity(opacity)
{
}

GLBillBoard::GLBillBoard(const GLBillBoard& other) :
	m_center(other.m_center), m_opacity(other.m_opacity)
{
}

struct Compare {
	bool operator ()(const GLBillBoard& l, const GLBillBoard& r) const
	{
		return
			mat(2,0) * l.cx() + mat(2,1) * l.cy() + mat(2,2) * l.cz() /*+ mat(2,3)*/ <
			mat(2,0) * r.cx() + mat(2,1) * r.cy() + mat(2,2) * r.cz() /*+ mat(2,3)*/;
	}
	Matrix4 mat;
};

GLBillBoards::GLBillBoards()
{
}

GLBillBoards::~GLBillBoards()
{
	glDeleteTextures(1, &m_tex0);
}

void GLBillBoards::init(float width, float height)
{
	m_width = width;
	m_height = height;
	
	m_program.init();
	m_program.addVertexSourceCode(vsrc);
	m_program.addFragmentSourceCode(fsrc);
	m_program.link();
	m_program.bind();
	m_program.setUniformValue("tex", 0);
	m_centerLocation = m_program.uniformLocation("center");
	m_opacityLocation = m_program.uniformLocation("opacity");
	m_program.release();

	glGenTextures(1, &m_tex0); {
		glBindTexture(GL_TEXTURE_2D, m_tex0);
		wxMemoryInputStream input(smoketex_jpg, smoketex_jpg_size);
		GLTexture::loadTexture(input, GL_TEXTURE_2D, GLTexture::LinearFiltering | GLTexture::Mipmap);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);	
	}
}

void GLBillBoards::draw(const Matrix4& view)
{
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_CULL_FACE);
	glEnable(GL_TEXTURE_2D);

	Compare comp;
	comp.mat = view;
	std::sort(m_billboards.begin(), m_billboards.end(), comp);
	
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, m_tex0);

	m_program.bind();
	for (size_t i = 0; i < m_billboards.size(); ++i) {
		m_program.setUniformValue(m_centerLocation, m_billboards[i].cx(), m_billboards[i].cy(), m_billboards[i].cz());
		m_program.setUniformValue(m_opacityLocation, m_billboards[i].m_opacity);
		
		glBegin(GL_QUADS);
		glTexCoord2f(0., 0.);
		glVertex3f(-m_width, -m_height, 0.);
		
		glTexCoord2f(1., 0.);
		glVertex3f(m_width, -m_height, 0.);

		glTexCoord2f(1., 1.);
		glVertex3f(m_width, m_height, 0.);

		glTexCoord2f(0., 1.);
		glVertex3f(-m_width, m_height, 0.);
		glEnd();
	}
	m_program.release();
}

void GLBillBoards::clear()
{
	m_billboards.clear();
}
	
void GLBillBoards::addBillBoard(const GLBillBoard& bb)
{
	m_billboards.push_back(bb);
}
