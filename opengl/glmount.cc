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
	//gl_TexCoord[0] = gl_MultiTexCoord0;
}
);

static const GLchar *fsrc = GLSL(120,
varying vec3 p;
uniform sampler2D tex0;
uniform sampler2D tex1;
uniform sampler2D tex2;
void main (void)
{
	vec3 t0 = texture2D(tex0, p.xy / 5.0).rgb; // rocky
	vec3 t1 = texture2D(tex1, p.xy / 5.0).rgb; // arid
	vec3 t2 = texture2D(tex2, p.xy / 5.0).rgb; // fertile
	//float factor = smoothstep(6.0, 7.0, p.z);
	//gl_FragColor = mix(t0, t1, factor);
	gl_FragColor = vec4(gl_Color.r * t0 + gl_Color.g * t1 + gl_Color.b * t2, 1.0);
}
); 

GLMount::GLMount() :
	m_vboRO(GL_ARRAY_BUFFER),
	m_vboRW(GL_ARRAY_BUFFER),
	m_ibo(GL_ELEMENT_ARRAY_BUFFER)
{
}

GLMount::~GLMount()
{
	glDeleteTextures(2, m_tex);
	m_vboRO.destroy();
	m_vboRW.destroy();
	m_ibo.destroy();
}

void GLMount::init(const Mount& mount, const Ground& ground, float x, float y, int nx, int ny)
{
	m_prog.init();
	m_prog.addVertexSourceCode(vsrc);
	m_prog.addFragmentSourceCode(fsrc);
	m_prog.link();

	glGenTextures(3, m_tex); 

	// Texture 0
	{
		glBindTexture(GL_TEXTURE_2D, m_tex[0]);
		wxMemoryInputStream input(rock_jpg, rock_jpg_size);
		GLTexture::loadTexture(input, GL_TEXTURE_2D, GLTexture::LinearFiltering | GLTexture::Mipmap);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);	
	}
	// Texture 1
	{
		glBindTexture(GL_TEXTURE_2D, m_tex[1]);
		wxMemoryInputStream input(arid_jpg, arid_jpg_size);
		GLTexture::loadTexture(input, GL_TEXTURE_2D, GLTexture::LinearFiltering | GLTexture::Mipmap);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);	
	}
	// Texture 2
	{
		glBindTexture(GL_TEXTURE_2D, m_tex[2]);
		wxMemoryInputStream input(grass_jpg, grass_jpg_size);
		GLTexture::loadTexture(input, GL_TEXTURE_2D, GLTexture::LinearFiltering | GLTexture::Mipmap);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);	
	}
	m_prog.bind();
	m_prog.setUniformValue("tex0", 0);
	m_prog.setUniformValue("tex1", 1);
	m_prog.setUniformValue("tex2", 2);
	m_prog.release();

	std::vector<float> vertices;
	for (int i = 0; i <= nx; ++i) {
	for (int j = 0; j <= ny; ++j) {
		addVertex(vertices, mount, ground, x + i - 0.5, y + j - 0.5);
	}}
	for (int i = 0; i < nx; ++i) {
	for (int j = 0; j < ny; ++j) {
		addVertex(vertices, mount, ground, x + i, y + j);
	}}
	
	GLuint mid = (nx + 1) * (ny + 1);
	std::vector<GLuint> indices;
	for (int i = 0; i < nx; ++i) {
	for (int j = 0; j < ny; ++j) {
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
	
	m_vboRO.create();
	m_vboRO.bind();
	m_vboRO.allocate(vertices.data(), sizeof (float) * vertices.size());
	m_vboRO.release();
	
	m_vboRW.create();
	m_vboRW.bind();
	//m_vboRW.allocate(
	m_vboRW.release();
	
	m_ibo.create();
	m_ibo.bind();
	m_ibo.allocate(indices.data(), sizeof (GLuint) * indices.size());
	m_ibo.release();
	
	m_count = indices.size();
}

void GLMount::addVertex(std::vector<float>& vs, const Mount& m, const Ground& ground, float x, float y)
{
	float alt = m.alt(x, y);
	// position
	vs.push_back(x);
	vs.push_back(y);
	vs.push_back(alt);
	// color
	int fx = std::floor(x);
	int cx = std::ceil(x);
	int fy = std::floor(y);
	int cy = std::ceil(y);
	
	if (fx < -1 || fy < -1 || cx > (int)ground.sizei() || cy > (int)ground.sizej()) {
		vs.push_back(0.0); // rocky
		vs.push_back(0.0); // arid
		vs.push_back(1.0); // fertile
		return;
	}
	
	
	if (fx < 0)
		fx = cx = 0;
	if (fy < 0)
		fy = cy = 0;
	
	if (cx >= (int)ground.sizei())
		cx = fx = ground.sizei() - 1;
	if (cy >= (int)ground.sizej())
		cy = fy = ground.sizej() - 1;
	
	// pas besoin d'interpolation
	if (fx == cx && fy == cy) {
		GroundCell::Types type = ground.at(cx, cy).get_type(); // rocky arid fertile
		vs.push_back(type == GroundCell::rocky ? 1.0 : 0.0); // rocky
		vs.push_back(type == GroundCell::arid ? 1.0 : 0.0); // arid
		vs.push_back(type == GroundCell::fertile ? 1.0 : 0.0); // fertile
		return;
	}
	
	x -= fx; // in [0,1[
	y -= fy; // in [0,1[

	GroundCell::Types type;
	type = ground.at(cx, cy).get_type();
	Vec3f a(type == GroundCell::rocky ? 1.0 : 0.0, type == GroundCell::arid ? 1.0 : 0.0, type == GroundCell::fertile ? 1.0 : 0.0);
	type = ground.at(fx, cy).get_type();
	Vec3f b(type == GroundCell::rocky ? 1.0 : 0.0, type == GroundCell::arid ? 1.0 : 0.0, type == GroundCell::fertile ? 1.0 : 0.0);
	type = ground.at(fx, fy).get_type();
	Vec3f c(type == GroundCell::rocky ? 1.0 : 0.0, type == GroundCell::arid ? 1.0 : 0.0, type == GroundCell::fertile ? 1.0 : 0.0);
	type = ground.at(cx, fy).get_type();
	Vec3f d(type == GroundCell::rocky ? 1.0 : 0.0, type == GroundCell::arid ? 1.0 : 0.0, type == GroundCell::fertile ? 1.0 : 0.0);
	Vec3f f = (1.0-x)*(1.0-y) * a
	        +    x   *(1.0-y) * b
	        +    x   *   y    * c
	        + (1.0-x)*   y    * d;
	vs.push_back(f.x()); // rocky
	vs.push_back(f.y()); // arid
	vs.push_back(f.z()); // fertile
}

#define BUFFER_OFFSET(i) ((char*)NULL + (i))
void GLMount::draw()
{
	glPushAttrib(GL_ENABLE_BIT);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);
	glDisable(GL_BLEND);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, m_tex[0]);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, m_tex[1]);
	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_2D, m_tex[2]);
	
	m_prog.bind();
	m_ibo.bind();

	glEnableClientState(GL_VERTEX_ARRAY);
	glEnableClientState(GL_COLOR_ARRAY);

	m_vboRO.bind();
	glVertexPointer(3, GL_FLOAT, sizeof (float) * (3+3), 0);
	glColorPointer( 3, GL_FLOAT, sizeof (float) * (3+3), BUFFER_OFFSET(sizeof (float) * 3));
	m_vboRO.release();
	
	m_vboRW.bind();
	m_vboRW.release();
	
	glDrawElements(GL_TRIANGLES, m_count, GL_UNSIGNED_INT, 0);
	
	glDisableClientState(GL_COLOR_ARRAY);
	glDisableClientState(GL_VERTEX_ARRAY);

	m_ibo.release();
	m_prog.release();

	glPopAttrib();
}
