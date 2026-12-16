#include "glbillboard.hh"
#include "gltexture.hh"
#include "texground.hh"

// vertex shader
static const GLchar *vsrc = R"(
layout(location = 0) in vec2 corner;
layout(location = 1) in vec2 texcoord;
layout(location = 2) in vec3 center;   // par instance
layout(location = 3) in float opacity; // par instance
uniform mat4 modelviewProjection;
uniform mat4 modelviewInverse;
out vec2 uv;
out float alpha;
void main(void)
{
	// effectue la rotation inverse avant de translater puis d'opérer les transformations standard
	gl_Position = modelviewProjection * vec4(mat3(modelviewInverse) * vec3(corner, 0.0) + center, 1.0);
	uv = texcoord;
	alpha = opacity;
}
)";

// fragment shader
static const GLchar *fsrc = R"(
in vec2 uv;
in float alpha;
uniform sampler2D tex;
out vec4 fragColor;
void main(void)
{
	vec4 tx = texture(tex, uv);
	if (tx.r < 0.1) discard;

	// texture noir et blanc / nuage blanc  :-/
	fragColor = vec4(1.0, 1.0, 1.0, tx.r * alpha);
}
)";

GLBillBoard::GLBillBoard(float x, float y, float z, float opacity) :
	m_center(x, y, z), m_opacity(opacity)
{
}

// le buffer d'instances lit les billboards tels quels : un centre puis une opacité
static_assert(sizeof (GLBillBoard) == 4 * sizeof (float), "GLBillBoard must be four packed floats");

GLBillBoards::GLBillBoards() :
	m_vbo(GL_ARRAY_BUFFER),
	m_instances(GL_ARRAY_BUFFER),
	m_uploaded(false),
	m_tex0(0)
{
}

GLBillBoards::~GLBillBoards()
{
	glDeleteTextures(1, &m_tex0);
}

void GLBillBoards::init(float w, float h)
{
	m_program.build(vsrc, fsrc);
	m_program.bind();
	m_program.setUniformValue("tex", 0);
	m_program.release();

	glGenTextures(1, &m_tex0);
	glBindTexture(GL_TEXTURE_2D, m_tex0);
	GLTexture::loadTexture(smoketex_jpg, smoketex_jpg_size, GL_TEXTURE_2D, GLTexture::LinearFiltering | GLTexture::Mipmap);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	// le carré, en éventail : coin (x, y) puis coordonnée de texture (s, t)
	const float vertices[16] =
	{
		-w,   -h,
		0.0f, 0.0f,

		+w,   -h,
		1.0f, 0.0f,

		+w,   +h,
		1.0f, 1.0f,

		-w,   +h,
		0.0f, 1.0f
	};

	m_vao.create();
	m_vao.bind();
	m_vbo.create();				// crée le VBO le plus petit du monde
	m_vbo.bind();
	m_vbo.allocate(vertices, sizeof vertices);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof (float) * (2+2), BUFFER_OFFSET(0));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof (float) * (2+2), BUFFER_OFFSET(sizeof (float) * 2));

	// un centre et une opacité par billboard
	m_instances.create();
	m_instances.bind();
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof (GLBillBoard), BUFFER_OFFSET(0));
	glVertexAttribDivisor(2, 1);
	glEnableVertexAttribArray(3);
	glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, sizeof (GLBillBoard), BUFFER_OFFSET(sizeof (Vec3f)));
	glVertexAttribDivisor(3, 1);
	m_vao.release();
	m_vbo.release();
}

void GLBillBoards::draw(const Matrix4 &projection, const Matrix4 &modelview)
{
	if (m_billboards.empty())
		return;

	if (!m_uploaded) {
		m_instances.bind();
		m_instances.allocate(m_billboards.data(), sizeof (GLBillBoard) * m_billboards.size(), GL_DYNAMIC_DRAW);
		m_instances.release();
		m_uploaded = true;
	}

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_CULL_FACE);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, m_tex0);

	m_program.bind();
	m_program.setUniformValue("modelviewProjection", projection * modelview);
	m_program.setUniformValue("modelviewInverse", modelview.inverse());
	glDepthMask(GL_FALSE);
	m_vao.bind();
	glDrawArraysInstanced(GL_TRIANGLE_FAN, 0, 4, m_billboards.size());
	m_vao.release();
	glDepthMask(GL_TRUE);
	m_program.release();
}

void GLBillBoards::clear()
{
	m_billboards.clear();
	m_uploaded = false;
}

void GLBillBoards::addBillBoard(const GLBillBoard& bb)
{
	m_billboards.push_back(bb);
	m_uploaded = false;
}
