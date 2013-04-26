#include "glmount.hh"
#include "gltexture.hh"
#include "sky30.hh"
#include <wx/mstream.h>
#include <cmath>

// ------------------------- GLSL shaders ------------------------------
static const GLchar *vsrc = GLSL(120,
varying vec3 p;
void main(void)
{
	p = gl_Vertex.xyz;
	gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
	gl_FrontColor = gl_Color;
	gl_TexCoord[0] = gl_MultiTexCoord0;
}
);

static const GLchar *fsrc = GLSL(120,
varying vec3 p;
uniform sampler2D tex0;
uniform sampler2D tex1;
void main (void)
{
	//gl_FragColor = 0.6 * gl_Color + 0.4 * texture2D(tex0, gl_TexCoord[0].st) + 0.4 * texture2D(tex1, gl_TexCoord[0].st);
	//gl_FragColor = vec4(sin(z)*sin(z), sin(1.2*z)*sin(1.2*z), sin(1.4*z)*sin(1.4*z), 1.0);
	
	gl_FragColor = texture2D(tex0, mod(p.xy, 1.0)); 
}
); 

GLMount::GLMount() :
	_prog(new GLShader())
{
}

GLMount::~GLMount()
{
	delete _prog;
	m_vbo.destroy();
}

constexpr float e1x = 1.0f;
constexpr float e1y = 0.0f;
constexpr float e2x = 0.5f;
constexpr float e2y = std::sqrt(0.75f);

void GLMount::init(const Mount& mount, float radius, int division, float centerX, float centerY)
{
	_prog->init();
	_prog->addVertexSourceCode(vsrc);
	_prog->addFragmentSourceCode(fsrc);
	_prog->link();

	// Texture 1
	glGenTextures(1, &_tex1);
	glBindTexture(GL_TEXTURE_2D, _tex1);
	GLubyte data[8][8][4];
	for (int x = 0; x < 8; ++x)
		for (int y = 0; y < 8; ++y) {
			data[x][y][0] = rand() % 256;
			data[x][y][1] = rand() % 256;
			data[x][y][2] = 255;
			data[x][y][3] = 255;
		}
	glTexImage2D(GL_TEXTURE_2D, 0, 4, 8, 8, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); // GL_LINEAR
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); // GL_LINEAR
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);	

	// Texture 2
	glGenTextures(1, &_tex2);
	glBindTexture(GL_TEXTURE_2D, _tex2);
	wxMemoryInputStream input(posy_jpg, posy_jpg_size);
	GLTexture::loadTexture(input, GL_TEXTURE_2D, GLTexture::InvertedY | GLTexture::LinearFiltering | GLTexture::Mipmap);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);	
	
	_prog->bind();
	_prog->setUniformValue("tex0", 0);
	_prog->setUniformValue("tex1", 1);
	_prog->release();

	std::vector<Vec3f> vertices;
	float c = radius / division;
	for (int i = -division; i < division; ++i) {
		for (int j = std::max(-division, -division - i); j < std::min(division, division - i); ++j) {
			float x = centerX + c * e2x * i + c * e1x * j;
			float y = centerY + c * e2y * i + c * e1y * j;
			addTriangle(mount, vertices, x, y, c);
		}
	}
	
	m_vbo.create();
	m_vbo.bind();
	m_vbo.allocate(vertices.data(), sizeof (Vec3f) * vertices.size());
	m_vbo.release();
	
	m_count = vertices.size();
}

void GLMount::draw()
{
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, _tex1);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, _tex2);
	
	_prog->bind();
	m_vbo.bind();

	glEnableClientState(GL_VERTEX_ARRAY);
	glVertexPointer(3, GL_FLOAT, 0, 0);
	
	glDrawArrays(GL_QUADS, 0, m_count);
	
	glDisableClientState(GL_VERTEX_ARRAY);

	m_vbo.release();
	_prog->release();
}

void GLMount::addTriangle(const Mount& mount, std::vector<Vec3f> &vertices, float x, float y, float c)
{
	Vec3f v0(x, y, mount.alt(x, y));
	Vec3f v1(x + c * e1x, y + c * e1y, mount.alt(x + c * e1x, y + c * e1y));
	Vec3f v2(x + c * e2x, y + c * e2y, mount.alt(x + c * e2x, y + c * e2y));
	Vec3f v3(x + c * e2x + c * e1x, y + c * e2y + c * e1y, mount.alt(x + c * e2x + c * e1x, y + c * e2y + c * e1y));
	vertices.push_back(v0);
	vertices.push_back(v1);
	vertices.push_back(v3);
	vertices.push_back(v2);
}
