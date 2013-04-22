#include "glcloud.hh"

static const GLchar *vsrc = GLSL(120,
void main(void) 
{
	gl_TexCoord[0] = gl_TextureMatrix[0] * gl_ModelViewMatrixInverse * gl_Vertex;
	gl_Position = gl_ProjectionMatrix * gl_Vertex;
	// il faut transformer les coord du monde en coord texture (-> [0,1])
}
);

static const GLchar *fsrc = GLSL(120,
uniform sampler3D tex;
void main(void)
{
	vec4 a = texture3D(tex, gl_TexCoord[0].stp);
	gl_FragColor = a;
}
);

GLCloud::GLCloud()
	: _layerCount(10)
	, _near(1.0)
	, _fare(100.0)
	, _lambda(1.0)
	, _program(new GLShader())
	, _data()
	, _updated(false)
{
}

GLCloud::~GLCloud()
{
	glDeleteTextures(1, &_textureId);
	delete _program;
}

void GLCloud::setLambda(float lambda)
{
	_lambda = lambda;
}

void GLCloud::setLayerCount(int layerCount)
{
	_layerCount = layerCount;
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
	if (!_updated)
		uploadTexture();

	glMatrixMode(GL_TEXTURE);
	glPushMatrix();
	glLoadIdentity();
	glTranslatef(0.0, 0.5, 0.0);
	glScalef(1.0 / _data.sizex(), 1.0 / _data.sizey(), 1.0 / _data.sizez());
	glScalef(1.0 / _lambda, 1.0 / _lambda, 1.0 / _lambda);

	_program->bind();
	glBegin(GL_QUADS);
	GLfloat z = - _fare;
	for (int i = 0; i < _layerCount; ++i) {
		const float big = 5.0;
		glVertex3f(-big, -big, z);
		glVertex3f(+big, -big, z);
		glVertex3f(+big, +big, z);
		glVertex3f(-big, +big, z);
		z += (_fare - _near) / (_layerCount - 1.0);
	}
	glEnd();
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
	_updated = true;
}
