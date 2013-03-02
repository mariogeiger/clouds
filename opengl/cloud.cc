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
	_program->setUniformValue(_program->uniformLocation("tex"), 0);
	_program->release();
	glGenTextures(1, &_textureId);
}

Cloud::~Cloud()
{
	glDeleteTextures(1, &_textureId);
	delete _program;
}

void Cloud::loadTexture(int sizex, int sizey, int sizez, double lambda, void *data)
{
	glBindTexture(GL_TEXTURE_3D, _textureId);
	glTexImage3D(GL_TEXTURE_3D, 0, GL_RGBA, sizex, sizey, sizez, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

	glActiveTexture(GL_TEXTURE0);
	glMatrixMode(GL_TEXTURE);
	glLoadIdentity();
	glTranslatef(0.0, 0.5, 0.0);
	glScalef(1.0 / sizex, 1.0 / sizey, 1.0 / sizez);
	glScalef(1.0 / lambda, 1.0 / lambda, 1.0 / lambda);
}

void Cloud::draw()
{
	//glEnable(GL_DEPTH_TEST);   
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_TEXTURE_3D);
	glEnable(GL_CULL_FACE);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_3D, _textureId);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
	_program->bind();
	glBegin(GL_QUADS);
	GLfloat z = - _maxVision;
	for (int i = 0; i < _layerCount; ++i) {
		glVertex3f(-_maxVision, -_maxVision, z); //! Si l'ouverture de la vision est de plus de 90° il faut agrandir les carres
		glVertex3f(+_maxVision, -_maxVision, z);
		glVertex3f(+_maxVision, +_maxVision, z);
		glVertex3f(-_maxVision, +_maxVision, z);
		z += _maxVision / _layerCount;
	}
	glEnd();
	_program->release();
}
