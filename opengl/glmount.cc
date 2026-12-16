#include "glmount.hh"
#include "gltexture.hh"
#include "texground.hh"
#include <vector>

// ------------------------- GLSL shaders ------------------------------
// vertex shader
static const GLchar *vsrc = R"(
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 soil; // rocheux, aride, fertile
uniform mat4 modelviewProjection;
out vec3 p;
out vec3 s;
void main(void)
{
	// envoie la position du sommet au fragment shader par interpolation linéaire
	p = position;
	// les proportions du sol, bornées comme l'était la couleur du pipeline fixe
	s = clamp(soil, 0.0, 1.0);
	gl_Position = modelviewProjection * vec4(position, 1.0);
}
)";

// fragment shader
static const GLchar *fsrc = R"(
in vec3 p;
in vec3 s;
uniform sampler2D tex0;
uniform sampler2D tex1;
uniform sampler2D tex2;
out vec4 fragColor;
void main(void)
{
	// récupère les textures (une texture tous les carrés 5x5)
	vec2 tx = p.xy / 5.0;
	vec3 t0 = texture(tex0, tx).rgb; // rocky
	vec3 t1 = texture(tex1, tx).rgb; // arid
	vec3 t2 = texture(tex2, tx).rgb; // fertile

	// combine les texures à l'aide des proportions du sol
	fragColor = vec4(s.r * t0 + s.g * t1 + s.b * t2, 1.0);
}
)";

namespace {
void addVertex(std::vector<float>& vs, const Mount& m, const Ground& ground, float x, float y)
{
	// position
	vs.push_back(x);
	vs.push_back(y);
	vs.push_back(m.alt(x, y));

	// proportions du sol
	Vec3d s = ground.soil(x, y);
	vs.push_back(s.x()); // rocky
	vs.push_back(s.y()); // arid
	vs.push_back(s.z()); // fertile
}
}

GLMount::GLMount() :
	m_tex{0, 0, 0},
	m_vbo(GL_ARRAY_BUFFER),
	m_ibo(GL_ELEMENT_ARRAY_BUFFER),
	m_count(0)
{
}

GLMount::~GLMount()
{
	free();
}

void GLMount::free()
{
	glDeleteTextures(3, m_tex);
	m_vao.destroy();
	m_vbo.destroy();
	m_ibo.destroy();
	m_prog.free();
}

void GLMount::init(const Mount& mount, const Ground& ground, float x, float y, int nx, int ny)
{
	// consruit le program shader
	m_prog.build(vsrc, fsrc);

	// charge les 3 textures : rocheux, aride, fertile
	const unsigned char *images[3] = { rock_jpg, arid_jpg, grass_jpg };
	const unsigned int sizes[3] = { rock_jpg_size, arid_jpg_size, grass_jpg_size };
	glGenTextures(3, m_tex);
	for (int i = 0; i < 3; ++i) {
		glBindTexture(GL_TEXTURE_2D, m_tex[i]);
		GLTexture::loadTexture(images[i], sizes[i], GL_TEXTURE_2D, GLTexture::LinearFiltering | GLTexture::Mipmap);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	}

	m_prog.bind();
	m_prog.setUniformValue("tex0", 0);
	m_prog.setUniformValue("tex1", 1);
	m_prog.setUniformValue("tex2", 2);
	m_prog.release();

	float morepoints = 8.0;
	nx *= morepoints;
	ny *= morepoints;

	// précalcule les sommets de la montagne une fois pour toute :
	// les coins des carrés, puis leurs centres
	std::vector<float> vertices;
	for (float i = 0; i <= nx; ++i) {
	for (float j = 0; j <= ny; ++j) {
		addVertex(vertices, mount, ground, x + (i - 0.5) / morepoints, y + (j - 0.5) / morepoints);
	}}
	for (float i = 0; i < nx; ++i) {
	for (float j = 0; j < ny; ++j) {
		addVertex(vertices, mount, ground, x + i / morepoints, y + j / morepoints);
	}}

	// chaque carré est un éventail de quatre triangles autour de son centre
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

	// upload les données sur le GPU une fois pour toute
	m_vao.create();
	m_vao.bind();
	m_vbo.create();
	m_vbo.bind();
	m_vbo.allocate(vertices.data(), sizeof (float) * vertices.size());
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof (float) * (3+3), BUFFER_OFFSET(0));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof (float) * (3+3), BUFFER_OFFSET(sizeof (float) * 3));
	m_ibo.create();
	m_ibo.bind();
	m_ibo.allocate(indices.data(), sizeof (GLuint) * indices.size());
	m_vao.release();
	m_vbo.release();
	m_ibo.release();

	m_count = indices.size();
}

void GLMount::draw(const Matrix4 &modelviewProjection)
{
	glEnable(GL_DEPTH_TEST);					// test de profondeur
	glEnable(GL_CULL_FACE);						// dessine pas back face
	glDisable(GL_BLEND);						// desactive mélange (écriture sur le color buffer bit)

	for (int i = 0; i < 3; ++i) {				// bind les texures
		glActiveTexture(GL_TEXTURE0 + i);
		glBindTexture(GL_TEXTURE_2D, m_tex[i]);
	}
	glActiveTexture(GL_TEXTURE0);

	m_prog.bind();
	m_prog.setUniformValue("modelviewProjection", modelviewProjection);
	m_vao.bind();
	glDrawElements(GL_TRIANGLES, m_count, GL_UNSIGNED_INT, BUFFER_OFFSET(0));
	m_vao.release();
	m_prog.release();
}
