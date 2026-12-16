#include "glforest.hh"
#include "gltexture.hh"
#include "vegtex.hh"
#include <vector>

// vertex shader
static const GLchar *vsrc = R"(
layout(location = 0) in vec2 texcoord;
layout(location = 1) in vec3 position;
layout(location = 2) in vec3 base;   // par instance : le pied de la plante
layout(location = 3) in vec3 extent; // par instance : largeur, largeur, hauteur
uniform mat4 modelviewProjection;
out vec2 uv;
void main(void)
{
	uv = texcoord;
	gl_Position = modelviewProjection * vec4(base + extent * position, 1.0);
}
)";

// fragment shader
static const GLchar *fsrc = R"(
in vec2 uv;
uniform sampler2D tex;
out vec4 fragColor;
void main(void)
{
	// test de transparence (ne dessine meme pas un pixel trop transparent)
	vec4 tx = texture(tex, uv);
	if (tx.a <= 0.9) discard;
	fragColor = tx;
}
)";

GLForest::GLForest() :
	m_vbo(GL_ARRAY_BUFFER),
	m_ibo(GL_ELEMENT_ARRAY_BUFFER),
	m_instances(GL_ARRAY_BUFFER),
	m_side{0, 0, 0},
	m_top{0, 0, 0}
{
}

GLForest::~GLForest()
{
	glDeleteTextures(species, m_side);
	glDeleteTextures(species - 1, m_top); // le buisson utilise la même texture dessus et de côté
}

void GLForest::init()
{
	m_program.build(vsrc, fsrc);
	m_program.bind();
	m_program.setUniformValue("tex", 0);
	m_program.release();

	// textures : les vues de côté ont leur pied en bas de l'image
	struct Image { const unsigned char *data; unsigned int size; int option; };
	const int common = GLTexture::LinearFiltering | GLTexture::Mipmap;
	const Image side[species] = {
		{ beech_png, beech_png_size, common | GLTexture::InvertedY },
		{ palm_png,  palm_png_size,  common | GLTexture::InvertedY },
		{ bush2_png, bush2_png_size, common },
	};
	const Image top[species - 1] = {
		{ beech_top_png, beech_top_png_size, common },
		{ palm_top_png,  palm_top_png_size,  common },
	};
	GLuint textures[2 * species - 1];
	glGenTextures(2 * species - 1, textures);
	for (int s = 0; s < 2 * species - 1; ++s) {
		const Image &image = s < species ? side[s] : top[s - species];
		glBindTexture(GL_TEXTURE_2D, textures[s]);
		GLTexture::loadTexture(image.data, image.size, GL_TEXTURE_2D, image.option);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	}
	for (int s = 0; s < species; ++s)
		m_side[s] = textures[s];
	m_top[0] = textures[species];
	m_top[1] = textures[species + 1];
	m_top[2] = m_side[2];

	// construction du VBO : coordonnée de texture (s, t) puis position (x, y, z)
	static const float vertices[] = {
		// 0-3
		0.0, 0.0,   -1.0, 0.0, 0.0,
		1.0, 0.0,    1.0, 0.0, 0.0,
		1.0, 1.0,    1.0, 0.0, 2.0,
		0.0, 1.0,   -1.0, 0.0, 2.0,
		// 4-7
		0.0, 0.0,    1.0, 0.0, 0.0,
		1.0, 0.0,   -1.0, 0.0, 0.0,
		1.0, 1.0,   -1.0, 0.0, 2.0,
		0.0, 1.0,    1.0, 0.0, 2.0,
		// 8-11
		0.0, 0.0,    0.0, -1.0, 0.0,
		1.0, 0.0,    0.0,  1.0, 0.0,
		1.0, 1.0,    0.0,  1.0, 2.0,
		0.0, 1.0,    0.0, -1.0, 2.0,
		// 12-15
		0.0, 0.0,    0.0,  1.0, 0.0,
		1.0, 0.0,    0.0, -1.0, 0.0,
		1.0, 1.0,    0.0, -1.0, 2.0,
		0.0, 1.0,    0.0,  1.0, 2.0,
		// 16-19 : le dessus
		0.0, 0.0,   -1.0, -1.0, 1.0,
		1.0, 0.0,    1.0, -1.0, 1.0,
		1.0, 1.0,    1.0,  1.0, 1.0,
		0.0, 1.0,   -1.0,  1.0, 1.0,
	};
	// chaque carré abcd devient les triangles abc et acd : les côtés, puis le dessus
	GLushort indices[30];
	for (int q = 0; q < 5; ++q) {
		const GLushort quad[6] = { 0, 1, 2, 0, 2, 3 };
		for (int k = 0; k < 6; ++k)
			indices[6 * q + k] = 4 * q + quad[k];
	}

	m_vao.create();
	m_vao.bind();
	m_vbo.create();
	m_vbo.bind();
	m_vbo.allocate(vertices, sizeof vertices);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof (float) * (2+3), BUFFER_OFFSET(0));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof (float) * (2+3), BUFFER_OFFSET(sizeof (float) * 2));
	m_ibo.create();
	m_ibo.bind();
	m_ibo.allocate(indices, sizeof indices);
	m_instances.create();
	m_vao.release();
	m_vbo.release();
	m_ibo.release();
}

void GLForest::draw(const Matrix4 &modelviewProjection, const Forest &forest, const Mount &mount)
{
	// les instances groupées par espèce : pied (x, y, z) puis taille (x, y, z)
	std::vector<float> instances[species];
	for (const Plant *p : forest.plants()) {
		std::vector<float> &v = instances[p->id()];
		const float width = p->width() * p->size();
		v.insert(v.end(), { float(p->x()), float(p->y()), float(mount.alt(p->x(), p->y())),
		                    width, width, float(p->height() * p->size()) });
	}
	std::vector<float> all;
	int first[species + 1] = { 0 };
	for (int s = 0; s < species; ++s) {
		all.insert(all.end(), instances[s].begin(), instances[s].end());
		first[s + 1] = all.size() / 6;
	}
	if (all.empty())
		return;

	glEnable(GL_CULL_FACE);						// dessine pas les face arrières
	glEnable(GL_DEPTH_TEST);					// test de profondeur
	glEnable(GL_BLEND);							// mélange lors de l'écriture du fragment sur le buffer
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // fonction de mélange

	m_program.bind();
	m_program.setUniformValue("modelviewProjection", modelviewProjection);
	m_vao.bind();
	m_instances.bind();
	m_instances.allocate(all.data(), sizeof (float) * all.size(), GL_DYNAMIC_DRAW);
	glActiveTexture(GL_TEXTURE0);
	for (int s = 0; s < species; ++s) {
		const int count = first[s + 1] - first[s];
		if (count == 0)
			continue;
		// ES 3.0 n'a pas d'instance de base : les attributs pointent sur la première plante de l'espèce
		const GLintptr offset = sizeof (float) * 6 * first[s];
		glEnableVertexAttribArray(2);
		glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof (float) * 6, BUFFER_OFFSET(offset));
		glVertexAttribDivisor(2, 1);
		glEnableVertexAttribArray(3);
		glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof (float) * 6, BUFFER_OFFSET(offset + sizeof (float) * 3));
		glVertexAttribDivisor(3, 1);

		glBindTexture(GL_TEXTURE_2D, m_side[s]);
		glDrawElementsInstanced(GL_TRIANGLES, 24, GL_UNSIGNED_SHORT, BUFFER_OFFSET(0), count);
		glBindTexture(GL_TEXTURE_2D, m_top[s]);
		glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, BUFFER_OFFSET(sizeof (GLushort) * 24), count);
	}
	m_instances.release();
	m_vao.release();
	m_program.release();
}
