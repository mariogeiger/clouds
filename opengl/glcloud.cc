#include "glcloud.hh"
#include <iostream>
#include <vector>
using namespace std;

static const GLchar *vsrc = GLSL(120,
void main(void) 
{
	gl_TexCoord[0] = gl_TextureMatrix[0] * gl_ModelViewMatrixInverse * gl_Vertex;
	gl_Position = gl_ProjectionMatrix * gl_Vertex;
}
);

static const GLchar *fsrc = GLSL(120,
uniform sampler3D tex;
void main(void)
{
	vec4 tx = texture3D(tex, gl_TexCoord[0].stp);
	gl_FragColor = smoothstep(0.0, 0.7, tx); // smoothstep for more sharp clouds
}
);

GLCloud::GLCloud() :
	_program(new GLShader()),
	_layerCount(10),
	_near(1.0),
	_fare(100.0),
	_data(),
	_updated(false),
	m_vbo(GL_ARRAY_BUFFER)
{
}

GLCloud::~GLCloud()
{
	glDeleteTextures(1, &_textureId);
	delete _program;
	m_vbo.destroy();
}

int GLCloud::layerCount() const
{
	return _layerCount;
}

void GLCloud::setLayerCount(int layerCount)
{
	_layerCount = layerCount;
	_updated = false;
}

void GLCloud::setVision(float near, float fare)
{
	_near = near;
	_fare = fare;
}

void GLCloud::setSize(int sizex, int sizey, int sizez)
{
	_data.resize(sizex, sizey, sizez);
	_updated = false;
}

void GLCloud::setVoxel(int x, int y, int z, GLuint voxel)
{
	_data(x, y, z) = voxel;
	_updated = false;
}

void GLCloud::init()
{
	_program->init();
	_program->addVertexSourceCode(vsrc);
	_program->addFragmentSourceCode(fsrc);
	_program->link();
	_program->bind();
	_program->setUniformValue("tex", 0);
	_program->release();
	glGenTextures(1, &_textureId);

	m_vbo.create();
}

void GLCloud::draw()
{
	glPushAttrib(GL_ENABLE_BIT);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_CULL_FACE);
	
	// bind _textureId sur la texture 0
	
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_3D, _textureId);
	if (!_updated) {
		uploadTexture();
		std::vector<Vec3f> vertices;
		GLfloat z = - _fare;
		GLfloat coeff = (_fare - _near) / (0.5 * _layerCount * (_layerCount + 1));
		for (int i = 0; i < _layerCount; ++i) {
			const float big = 50.0;
			vertices.push_back(Vec3f(-big, -big, z));
			vertices.push_back(Vec3f(+big, -big, z));
			vertices.push_back(Vec3f(+big, +big, z));
			vertices.push_back(Vec3f(-big, +big, z));
			z += (_layerCount - i) * coeff;
		}
		m_vbo.bind();
		m_vbo.allocate(vertices.data(), sizeof (Vec3f) * vertices.size());
		m_vbo.release();
		_updated = true;
	}

	glMatrixMode(GL_TEXTURE);
	glPushMatrix();
	glLoadIdentity();
	glScalef(1.0 / _data.sizex(), 1.0 / _data.sizey(), 1.0 / _data.sizez());
	glMatrixMode(GL_MODELVIEW);

	_program->bind();
	m_vbo.bind();

	glEnableClientState(GL_VERTEX_ARRAY);
	glVertexPointer(3, GL_FLOAT, 0, 0);
	
	glDrawArrays(GL_QUADS, 0, _layerCount * 4);
	
	glDisableClientState(GL_VERTEX_ARRAY);

	m_vbo.release();
	_program->release();

	glPopMatrix();
	glPopAttrib();
}

void GLCloud::uploadTexture()
{
	glTexImage3D(GL_TEXTURE_3D, 0, 4, _data.sizex(), _data.sizey(), _data.sizez(), 
	             0, GL_RGBA, GL_UNSIGNED_BYTE, _data.data());

	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_BORDER);
}
