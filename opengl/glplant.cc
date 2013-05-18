#include "glplant.hh"
#include <vector>

//static const GLchar *vsrc = GLSL(120,
//void main(void) 
//{
	//gl_TexCoord[0] = gl_MultiTexCoord0;
	//gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
//}	
//);

//static const GLchar *fsrc = GLSL(120,
//uniform sampler2D tex;
//void main(void)
//{
	//vec4 tx = texture2D(tex, gl_TexCoord[0].st);
	//if (tx.a < 0.5) discard;
	//gl_FragColor = tx;
//}
//);

GLPlant::GLPlant() :
	m_vbo(GL_ARRAY_BUFFER)
{
}

GLPlant::~GLPlant()
{
}

void GLPlant::init()
{
	//m_program.init();
	//m_program.addVertexSourceCode(vsrc);
	//m_program.addFragmentSourceCode(fsrc);
	//m_program.link();
	//m_program.bind();
	//m_program.setUniformValue("tex", 0);
	//m_program.release();
	static const float v[] = {
		// 0-3
		0.0, 0.0,   -1.0, 0.0, 0.0,
		1.0, 0.0,    1.0, 0.0, 0.0,
		1.0, 1.0,    1.0, 0.0, 2.0,
		0.0, 1.0,   -1.0, 0.0, 2.0,
		// 4-7
		0.0, 0.0,    1.0, 0.0, 0.0,
		1.0, 0.0,   -1.0, 0.0, 0.0,
		1.0, 1.0,   -1.0, 0.0, 2.0,
		0.0, 1.0,    1.0, 0.0, 2.0,
		// 8-11
		0.0, 0.0,    0.0, -1.0, 0.0,
		1.0, 0.0,    0.0,  1.0, 0.0,
		1.0, 1.0,    0.0,  1.0, 2.0,
		0.0, 1.0,    0.0, -1.0, 2.0,
		// 12-15
		0.0, 0.0,    0.0,  1.0, 0.0,
		1.0, 0.0,    0.0, -1.0, 0.0,
		1.0, 1.0,    0.0, -1.0, 2.0,
		0.0, 1.0,    0.0,  1.0, 2.0,
		// 16-19
		0.0, 0.0,   -1.0, -1.0, 1.0,
		1.0, 0.0,    1.0, -1.0, 1.0,
		1.0, 1.0,    1.0,  1.0, 1.0,
		0.0, 1.0,   -1.0,  1.0, 1.0,
	};
	
	m_vbo.create();
	m_vbo.bind();
	m_vbo.allocate(v, sizeof v);
	m_vbo.release();
}

void GLPlant::draw(GLuint sideview, GLuint topview)
{
	glEnable(GL_CULL_FACE);
	glEnable(GL_TEXTURE_2D);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_ALPHA_TEST);
	glAlphaFunc(GL_GREATER, 0.9f);

	glActiveTexture(GL_TEXTURE0);

	//m_program.bind();
	glEnableClientState(GL_VERTEX_ARRAY);
	glEnableClientState(GL_TEXTURE_COORD_ARRAY);

	m_vbo.bind();
	glClientActiveTexture(GL_TEXTURE0);
	glTexCoordPointer(2, GL_FLOAT, sizeof (float) * (3+2), 0);
	glVertexPointer(  3, GL_FLOAT, sizeof (float) * (3+2), BUFFER_OFFSET(sizeof (float) * 2));
	m_vbo.release();

	glBindTexture(GL_TEXTURE_2D, sideview);
	glDrawArrays(GL_QUADS, 0, 16);
	glBindTexture(GL_TEXTURE_2D, topview);
	glDrawArrays(GL_QUADS, 16, 4);

	glDisableClientState(GL_VERTEX_ARRAY);
	glDisableClientState(GL_TEXTURE_COORD_ARRAY);
	//m_program.release();
}
