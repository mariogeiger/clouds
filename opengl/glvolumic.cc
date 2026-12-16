#include "glvolumic.hh"
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

static const GLchar *vsrc = R"(
layout(location = 0) in vec3 position;  // dans le repère de la caméra
layout(location = 1) in float thickness; // la distance à la tranche suivante, le long de l'axe de vue
uniform mat4 projection;
uniform mat4 textureFromEye;
out vec3 texcoord;
out vec3 eye;
out float depth;
void main(void)
{
	texcoord = (textureFromEye * vec4(position, 1.0)).xyz;
	eye = position;
	depth = thickness;
	gl_Position = projection * vec4(position, 1.0);
}
)";

static const GLchar *fsrc = R"(
in vec3 texcoord;
in vec3 eye;
in float depth;
uniform sampler3D tex;
out vec4 fragColor;
void main(void)
{
	vec4 voxel = smoothstep(0.0, 0.7, texture(tex, texcoord)); // smoothstep for more sharp clouds
	// voxel.a est l'opacité d'un voxel (une unité) de nuage ; la tranche représente le nuage jusqu'à
	// la suivante, que le rayon de l'oeil atteint après depth * |eye| / |eye.z| unités
	float path = depth * length(eye) / -eye.z;
	fragColor = vec4(voxel.rgb, 1.0 - pow(1.0 - voxel.a, path));
}
)";

GLVolumic::GLVolumic() :
	_textureId(0),
	_layerCount(10),
	_near(1.0),
	_fare(100.0),
	_fovy(75.0),
	_aspect(1.0),
	_data(),
	_updatedTex(false),
	_updatedVBO(false),
	m_vbo(GL_ARRAY_BUFFER),
	m_ibo(GL_ELEMENT_ARRAY_BUFFER)
{
}

GLVolumic::~GLVolumic()
{
	glDeleteTextures(1, &_textureId);
}

int GLVolumic::layerCount() const
{
	return _layerCount;
}

void GLVolumic::setLayerCount(int layerCount)
{
	_layerCount = layerCount;
	_updatedVBO = false;
}

void GLVolumic::setVision(float near, float fare)
{
	_near = near;
	_fare = fare;
	_updatedVBO = false;
}

void GLVolumic::setField(float fovy, float aspect)
{
	_fovy = fovy;
	_aspect = aspect;
	_updatedVBO = false;
}

void GLVolumic::setSize(int sizex, int sizey, int sizez)
{
	_data.resize(sizex + 2, sizey + 2, sizez + 2);
	std::fill(_data.data(), _data.data() + _data.size(), 0u);
	_updatedTex = false;
}

void GLVolumic::setVoxel(int x, int y, int z, GLuint voxel)
{
	_data(x + 1, y + 1, z + 1) = voxel;
	_updatedTex = false;
}

void GLVolumic::init()
{
	_program.build(vsrc, fsrc);
	_program.bind();
	_program.setUniformValue("tex", 0);
	_program.release();

	glGenTextures(1, &_textureId);
	glBindTexture(GL_TEXTURE_3D, _textureId);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

	m_vao.create();
	m_vao.bind();
	m_vbo.create();
	m_vbo.bind();
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof (float) * (3+1), BUFFER_OFFSET(0));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof (float) * (3+1), BUFFER_OFFSET(sizeof (float) * 3));
	m_ibo.create();
	m_ibo.bind();
	m_vao.release();
	m_vbo.release();
	m_ibo.release();
}

void GLVolumic::draw(const Matrix4 &projection, const Matrix4 &modelview)
{
	if (_layerCount <= 0)
		return;

	// bind _textureId sur la texture 0
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_3D, _textureId);

	if (!_updatedTex) {
		uploadTexture();
		_updatedTex = true;
	}
	if (!_updatedVBO) {
		updateVBO();
		_updatedVBO = true;
	}

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_CULL_FACE);

	// caméra -> monde -> voxel (x + 1, y + 1, z + 1) de la texture entourée -> [0, 1]^3
	const Matrix4 textureFromEye =
		Matrix4::scale(1.0 / _data.sizex(), 1.0 / _data.sizey(), 1.0 / _data.sizez())
		* Matrix4::translate(1.0, 1.0, 1.0)
		* modelview.inverse();

	_program.bind();
	_program.setUniformValue("projection", projection);
	_program.setUniformValue("textureFromEye", textureFromEye);
	m_vao.bind();
	glDrawElements(GL_TRIANGLES, 6 * _layerCount, GL_UNSIGNED_INT, BUFFER_OFFSET(0));
	m_vao.release();
	_program.release();
}

void GLVolumic::uploadTexture()
{
	glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
	glTexImage3D(GL_TEXTURE_3D, 0, GL_RGBA8, _data.sizex(), _data.sizey(), _data.sizez(),
	             0, GL_RGBA, GL_UNSIGNED_BYTE, _data.data());
}

void GLVolumic::updateVBO()
{
	// des tranches de plus en plus serrées vers la caméra ; chacune couvre exactement le champ de vision
	// sommets : position (x, y, z) puis épaisseur de la tranche
	std::vector<float> vertices;
	std::vector<GLuint> indices;
	GLfloat z = - _fare;
	GLfloat coeff = (_fare - _near) / (0.5 * _layerCount * (_layerCount + 1));
	const float slope = std::tan(_fovy / 2.0 * M_PI / 180.0);
	for (int i = 0; i < _layerCount; ++i) {
		const float big = slope * z; // négatif : l'ordre des coins rend la tranche face à la caméra
		const float thickness = (_layerCount - i) * coeff;
		const GLuint first = vertices.size() / 4;
		vertices.insert(vertices.end(), { -big * _aspect, -big, z, thickness,
		                                  +big * _aspect, -big, z, thickness,
		                                  +big * _aspect, +big, z, thickness,
		                                  -big * _aspect, +big, z, thickness });
		for (GLuint k : { 0u, 1u, 2u, 0u, 2u, 3u })
			indices.push_back(first + k);
		z += thickness;
	}
	m_vbo.bind();
	m_vbo.allocate(vertices.data(), sizeof (float) * vertices.size());
	m_vbo.release();
	m_vao.bind();
	m_ibo.bind();
	m_ibo.allocate(indices.data(), sizeof (GLuint) * indices.size());
	m_vao.release();
	m_ibo.release();
}
