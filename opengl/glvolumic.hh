#ifndef __GLVOLUMIC_HH__
#define __GLVOLUMIC_HH__

#include "glshader.hh"
#include "glbuffer.hh"
#include "array3d.hh"

// rendu volumique : des tranches perpendiculaires à la vue, du fond vers l'avant,
// échantillonnent une texture 3D des voxels du ciel ; chaque tranche rend le nuage jusqu'à la suivante,
// si bien que l'image converge quand le nombre de tranches augmente
class GLVolumic
{
public:
	GLVolumic();
	GLVolumic(const GLVolumic &) = delete;
	~GLVolumic();

	int layerCount() const;

	void setLayerCount(int layerCount);
	// les tranches vont de la distance near à la distance fare de la caméra
	void setVision(float near, float fare);
	// l'angle vertical (en degrés) et le rapport largeur/hauteur de la projection, que les tranches couvrent
	void setField(float fovy, float aspect);
	void setSize(int sizex, int sizey, int sizez);
	// voxel en ABGR : 0xAABBGGRR
	void setVoxel(int x, int y, int z, GLuint voxel);

	void init();
	void draw(const Matrix4 &projection, const Matrix4 &modelview);
private:
	void uploadTexture();
	void updateVBO();

	GLuint _textureId;
	GLShader _program;

	int _layerCount;
	float _near, _fare;
	float _fovy, _aspect;

	// les voxels entourés d'une couche transparente : avec GL_CLAMP_TO_EDGE elle joue le rôle
	// de la bordure (0, 0, 0, 0) de GL_CLAMP_TO_BORDER, que OpenGL ES 3.0 n'a pas
	Array3D<GLuint> _data;
	bool _updatedTex;
	bool _updatedVBO;

	GLVertexArray m_vao;
	GLBuffer m_vbo;
	GLBuffer m_ibo;
};

#endif
