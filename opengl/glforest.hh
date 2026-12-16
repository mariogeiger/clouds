#ifndef __GLFOREST_HH__
#define __GLFOREST_HH__

/* Dessine chaque plante par trois plans perpandiculaires texturés
 *              +
 *             /|
 *     +------+-------+
 *     |     /|       |
 *     |    + |       |-+
 *     |    | |       |/
 *     +----| +-------+
 *    /     |/       /|
 *   +------+-------+ |
 *     |    | |       |
 *     +----| +-------+
 *          |/ ^
 *          +   \
 *               +------ origine (0,0,0)
 *
 * Toutes les plantes d'une espèce sont dessinées en un seul appel, une instance par plante.
 */

#include "glbuffer.hh"
#include "glshader.hh"
#include "forest.hh"
#include "mount.hh"

class GLForest
{
public:
	GLForest();
	~GLForest();

	void init();
	void draw(const Matrix4 &modelviewProjection, const Forest &forest, const Mount &mount);
private:
	static const int species = 3; // hêtre, palmier, buisson : Plant::id()

	GLShader m_program;
	GLVertexArray m_vao;
	GLBuffer m_vbo;
	GLBuffer m_ibo;
	GLBuffer m_instances;
	GLuint m_side[species]; // texture des plans verticaux
	GLuint m_top[species];  // texture du plan horizontal
};

#endif
