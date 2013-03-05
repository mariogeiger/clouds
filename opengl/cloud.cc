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
	gl_FragColor = texture3D(tex, gl_TexCoord[0].xyz);
}
);

Cloud::Cloud(int layerCount, float maxVision)
	: _layerCount(layerCount)
	, _maxVision(maxVision)
{
	_program = new Shader();
	_program->addVertexSourceCode(vsrc);
	_program->addFragmentSourceCode(fsrc);
	_program->link();
	_program->bind();
	_program->setUniformValue("tex", 0);
	_program->release();
	glGenTextures(1, &_textureId);
}

Cloud::~Cloud()
{
	glDeleteTextures(1, &_textureId);
	delete _program;
}

void Cloud::setLambda(float lambda)
{
	_lambda = lambda;
}
	
void Cloud::loadTexture(int sizex, int sizey, int sizez, void *data)
{
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_3D, _textureId);
	glTexImage3D(GL_TEXTURE_3D, 0, 4, sizex, sizey, sizez, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
	_sizex = sizex;
	_sizey = sizey;
	_sizez = sizez;
}

void Cloud::draw()
{
	glEnable(GL_DEPTH_TEST);   
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_TEXTURE_3D);
	glEnable(GL_CULL_FACE);
	glActiveTexture(GL_TEXTURE0); // active la texture 0
	glBindTexture(GL_TEXTURE_3D, _textureId);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_BORDER);

	glMatrixMode(GL_TEXTURE);
	glPushMatrix();
	glLoadIdentity();
	glTranslatef(0.0, 0.5, 0.0);
	glScalef(1.0 / _sizex, 1.0 / _sizey, 1.0 / _sizez);
	glScalef(1.0 / _lambda, 1.0 / _lambda, 1.0 / _lambda);

	_program->bind();
	glBegin(GL_QUADS);
	GLfloat z = - _maxVision;
	for (int i = 0; i < _layerCount; ++i) {
		const float big = 1000.0;
		glVertex3f(-big, -big, z);
		glVertex3f(+big, -big, z);
		glVertex3f(+big, +big, z);
		glVertex3f(-big, +big, z);
		z += _maxVision / _layerCount;
	}
	glEnd();
	_program->release();

	glPopMatrix();
	glDisable(GL_TEXTURE_3D);
}
