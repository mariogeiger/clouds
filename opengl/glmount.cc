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
	
	vec4 t0 = texture2D(tex0, p.xy / 5.0);
	vec4 t1 = texture2D(tex1, p.xy / 5.0);
	float factor = smoothstep(6.0, 7.0, p.z);
	gl_FragColor = mix(t0, t1, factor);
}
); 

GLMount::GLMount() :
	m_prog(new GLShader()),
	m_vbo(GL_ARRAY_BUFFER),
	m_ibo(GL_ELEMENT_ARRAY_BUFFER)
{
}

GLMount::~GLMount()
{
	glDeleteTextures(1, &m_tex0);
	glDeleteTextures(2, &m_tex1);
	delete m_prog;
	m_vbo.destroy();
	m_ibo.destroy();
}

void GLMount::init(const Mount& mount, float x, float y, int nx, int ny)
{
	m_prog->init();
	m_prog->addVertexSourceCode(vsrc);
	m_prog->addFragmentSourceCode(fsrc);
	m_prog->link();

	// Texture 1
	glGenTextures(1, &m_tex0); {
		glBindTexture(GL_TEXTURE_2D, m_tex0);
		wxMemoryInputStream input(grass_jpg, grass_jpg_size);
		GLTexture::loadTexture(input, GL_TEXTURE_2D, GLTexture::LinearFiltering | GLTexture::Mipmap);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);	
	}

	// Texture 2
	glGenTextures(1, &m_tex1); {
		glBindTexture(GL_TEXTURE_2D, m_tex1);
		wxMemoryInputStream input(rock_jpg, rock_jpg_size);
		GLTexture::loadTexture(input, GL_TEXTURE_2D, GLTexture::LinearFiltering | GLTexture::Mipmap);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);	
	}
	m_prog->bind();
	m_prog->setUniformValue("tex0", 0);
	m_prog->setUniformValue("tex1", 1);
	m_prog->release();

	std::vector<Vec3f> vertices;
	for (int i = 0; i <= nx; ++i) {
	for (int j = 0; j <= ny; ++j) {
		addVertex(vertices, mount, x + i - 0.5, x + j - 0.5);
	}}
	for (int i = 0; i < nx; ++i) {
	for (int j = 0; j < ny; ++j) {
		addVertex(vertices, mount, x + i, x + j);
	}}
	
	GLuint mid = (nx + 1) * (ny + 1);
	std::vector<GLuint> indices;
	for (GLuint i = 0; i < nx; ++i) {
	for (GLuint j = 0; j < ny; ++j) {
		GLuint id = ny * i + j;
		GLuint id2 = (ny + 1) * i + j;
		// 1
		indices.push_back(mid + id);
		indices.push_back(id2);
		indices.push_back(id2 + ny + 1);
		// 2
		indices.push_back(mid + id);
		indices.push_back(id2 + ny + 1);
		indices.push_back(id2 + ny + 2);
		// 3
		indices.push_back(mid + id);
		indices.push_back(id2 + ny + 2);
		indices.push_back(id2 + 1);
		// 4
		indices.push_back(mid + id);
		indices.push_back(id2 + 1);
		indices.push_back(id2);
	}}
	
	m_vbo.create();
	m_vbo.bind();
	m_vbo.allocate(vertices.data(), sizeof (Vec3f) * vertices.size());
	m_vbo.release();
	
	m_ibo.create();
	m_ibo.bind();
	m_ibo.allocate(indices.data(), sizeof (GLuint) * indices.size());
	m_ibo.release();
	
	m_count = indices.size();
}

void GLMount::addVertex(std::vector<Vec3f>& vs, const Mount& m, float x, float y)
{
	vs.push_back(Vec3f(x, y, m.alt(x, y)));
}

void GLMount::draw()
{
	glPushAttrib(GL_ENABLE_BIT);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, m_tex0);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, m_tex1);
	
	m_prog->bind();
	m_vbo.bind();
	m_ibo.bind();

	glEnableClientState(GL_VERTEX_ARRAY);
	glVertexPointer(3, GL_FLOAT, 0, 0);
	
	glPolygonMode(GL_BACK, GL_LINE);
	glDrawElements(GL_TRIANGLES, m_count, GL_UNSIGNED_INT, 0);
	
	glDisableClientState(GL_VERTEX_ARRAY);

	m_ibo.release();
	m_vbo.release();
	m_prog->release();

	glPopAttrib();
}
