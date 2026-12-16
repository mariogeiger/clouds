#include "glskybox.hh"
#include "gltexture.hh"

// ------------------------- GLSL shaders ------------------------------
// vertex shader
static const GLchar *vsrc = R"(
layout(location = 0) in vec3 position;
uniform mat4 projection;
uniform mat4 modelview;
out vec3 direction;
void main(void)
{
	// ignore la partie translation de la matrice MODELVIEW
	gl_Position = projection * mat4(mat3(modelview)) * vec4(position, 1.0);
	// la direction du sommet sert de coordonnée de texture
	direction = position;
}
)";

// fragment shader
static const GLchar *fsrc = R"(
in vec3 direction;
uniform samplerCube tex0;
out vec4 fragColor;
void main(void)
{
	fragColor = texture(tex0, direction);
}
)";

GLSkybox::GLSkybox() :
	m_texture(0),
	m_vbo(GL_ARRAY_BUFFER),
	m_ibo(GL_ELEMENT_ARRAY_BUFFER)
{
}

GLSkybox::~GLSkybox()
{
	glDeleteTextures(1, &m_texture);
}

void GLSkybox::init()
{
	// génère la texture et crée le program shader
	glGenTextures(1, &m_texture);
	glBindTexture(GL_TEXTURE_CUBE_MAP, m_texture);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	m_program.build(vsrc, fsrc);
	m_program.bind();
	m_program.setUniformValue("tex0", 0);
	m_program.release();

	// six faces carrées, vues de l'intérieur
	static const GLfloat vertices[72] = {
		// -Z
		-1.0, +1.0, -1.0,
		-1.0, -1.0, -1.0,
		+1.0, -1.0, -1.0,
		+1.0, +1.0, -1.0,
		// -X
		-1.0, +1.0, +1.0,
		-1.0, -1.0, +1.0,
		-1.0, -1.0, -1.0,
		-1.0, +1.0, -1.0,
		// +Z
		+1.0, +1.0, +1.0,
		+1.0, -1.0, +1.0,
		-1.0, -1.0, +1.0,
		-1.0, +1.0, +1.0,
		// +X
		+1.0, +1.0, -1.0,
		+1.0, -1.0, -1.0,
		+1.0, -1.0, +1.0,
		+1.0, +1.0, +1.0,
		// -Y
		-1.0, -1.0, -1.0,
		-1.0, -1.0, +1.0,
		+1.0, -1.0, +1.0,
		+1.0, -1.0, -1.0,
		// +Y
		+1.0, +1.0, -1.0,
		+1.0, +1.0, +1.0,
		-1.0, +1.0, +1.0,
		-1.0, +1.0, -1.0
	};
	// chaque carré abcd devient les triangles abc et acd, de même orientation
	GLushort indices[36];
	for (int f = 0; f < 6; ++f) {
		const GLushort quad[6] = { 0, 1, 2, 0, 2, 3 };
		for (int k = 0; k < 6; ++k)
			indices[6 * f + k] = 4 * f + quad[k];
	}

	m_vao.create();
	m_vao.bind();
	m_vbo.create();
	m_vbo.bind();
	m_vbo.allocate(vertices, sizeof vertices);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));
	m_ibo.create();
	m_ibo.bind();
	m_ibo.allocate(indices, sizeof indices);
	m_vao.release();
	m_vbo.release();
	m_ibo.release();
}

void GLSkybox::loadTexture(int faceId, unsigned int size, const unsigned char *data)
{
	glBindTexture(GL_TEXTURE_CUBE_MAP, m_texture);
	GLTexture::loadTexture(data, size, GL_TEXTURE_CUBE_MAP_POSITIVE_X + faceId, GLTexture::LinearFiltering);
}

void GLSkybox::draw(const Matrix4 &projection, const Matrix4 &modelview)
{
	glDisable(GL_DEPTH_TEST);						// derrière tout le reste
	glDepthMask(GL_FALSE);							// ne pas écrire sur le DEPTH BUFFER
	glEnable(GL_CULL_FACE);
	glDisable(GL_BLEND);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_CUBE_MAP, m_texture);

	m_program.bind();
	m_program.setUniformValue("projection", projection);
	m_program.setUniformValue("modelview", modelview);
	m_vao.bind();
	glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_SHORT, BUFFER_OFFSET(0));
	m_vao.release();
	m_program.release();

	glDepthMask(GL_TRUE);
}
