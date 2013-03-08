#include "cloud.hh"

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

Cloud::Cloud()
	: _layerCount(10)
	, _near(1.0)
	, _fare(100.0)
	, _lambda(1.0)
	, _program(new Shader())
	, _data(0)
	, _updated(false)
{
}

Cloud::~Cloud()
{
	glDeleteTextures(1, &_textureId);
	delete _program;
	if (_data)
		delete[] _data;
}

void Cloud::setLambda(float lambda)
{
	_lambda = lambda;
}

void Cloud::setLayerCount(int layerCount)
{
	_layerCount = layerCount;
}

void Cloud::setVision(float near, float fare)
{
	_near = near;
	_fare = fare;
}

void Cloud::setSize(int sizex, int sizey, int sizez)
{
	_sizex = sizex;
	_sizey = sizey;
	_sizez = sizez;

	if (_data)
		delete[] _data;
	_data = new GLuint[_sizez * _sizey * _sizex];
	_updated = false;
}

void Cloud::setVoxel(int x, int y, int z, GLuint voxel)
{
	_data[_sizex * _sizey * z + _sizex * y + x] = voxel;
	_updated = false;
}

void Cloud::init()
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

void Cloud::draw()
{
	glPushAttrib(GL_ENABLE_BIT);
	glEnable(GL_DEPTH_TEST);   
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_TEXTURE_3D);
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
	glScalef(1.0 / _sizex, 1.0 / _sizey, 1.0 / _sizez);
	glScalef(1.0 / _lambda, 1.0 / _lambda, 1.0 / _lambda);

	_program->bind();
	glBegin(GL_QUADS);
	GLfloat z = - _fare;
	for (int i = 0; i < _layerCount; ++i) {
		const float big = 1000.0;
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

void Cloud::uploadTexture()
{
	glTexImage3D(GL_TEXTURE_3D, 0, 4, _sizex, _sizey, _sizez, 0, GL_RGBA, GL_UNSIGNED_BYTE, _data);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_BORDER);
	_updated = true;
}
