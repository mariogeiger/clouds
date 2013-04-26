#include "glmount.hh"
#include "gltexture.hh"
#include "texground.hh"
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
	
	vec4 t0 = texture2D(tex0, mod(p.xy, 1.0));
	vec4 t1 = texture2D(tex1, mod(p.xy, 1.0));
	float factor = smoothstep(6.0, 7.0, p.z);
	gl_FragColor = mix(t0, t1, factor);
}
); 

GLMount::GLMount() :
	_prog(new GLShader())
{
}

GLMount::~GLMount()
{
	glDeleteTextures(1, &_tex0);
	glDeleteTextures(2, &_tex1);
	delete _prog;
	m_vbo.destroy();
}

void GLMount::init(const Mount& mount, int nx, int ny)
{
	_prog->init();
	_prog->addVertexSourceCode(vsrc);
	_prog->addFragmentSourceCode(fsrc);
	_prog->link();

	// Texture 1
	glGenTextures(1, &_tex0); {
		glBindTexture(GL_TEXTURE_2D, _tex0);
		wxMemoryInputStream input(grass_jpg, grass_jpg_size);
		GLTexture::loadTexture(input, GL_TEXTURE_2D, GLTexture::LinearFiltering | GLTexture::Mipmap);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);	
	}

	// Texture 2
	glGenTextures(1, &_tex1); {
		glBindTexture(GL_TEXTURE_2D, _tex1);
		wxMemoryInputStream input(rock_jpg, rock_jpg_size);
		GLTexture::loadTexture(input, GL_TEXTURE_2D, GLTexture::LinearFiltering | GLTexture::Mipmap);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);	
	}
	_prog->bind();
	_prog->setUniformValue("tex0", 0);
	_prog->setUniformValue("tex1", 1);
	_prog->release();

	std::vector<Vec3f> vertices;
	for (int i = 0; i < nx; ++i) {
	for (int j = 0; j < ny; ++j) {
		addVertex(vertices, mount, i - 0.5, j - 0.5);
		addVertex(vertices, mount, i + 0.5, j - 0.5);
		addVertex(vertices, mount, i + 0.5, j + 0.5);
		addVertex(vertices, mount, i - 0.5, j + 0.5);
	}}
	
	m_vbo.create();
	m_vbo.bind();
	m_vbo.allocate(vertices.data(), sizeof (Vec3f) * vertices.size());
	m_vbo.release();
	
	m_count = vertices.size();
}

void GLMount::addVertex(std::vector<Vec3f>& vs, const Mount& m, float x, float y)
{
	vs.push_back(Vec3f(x, y, m.alt(x, y)));
}

void GLMount::draw()
{
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, _tex0);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, _tex1);
	
	_prog->bind();
	m_vbo.bind();

	glEnableClientState(GL_VERTEX_ARRAY);
	glVertexPointer(3, GL_FLOAT, 0, 0);
	
	glDrawArrays(GL_QUADS, 0, m_count);
	
	glDisableClientState(GL_VERTEX_ARRAY);

	m_vbo.release();
	_prog->release();
}
