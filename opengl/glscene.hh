#ifndef __GLSCENE_HH__
#define __GLSCENE_HH__

#include "glvolumic.hh"
#include "glbillboard.hh"
#include "glskybox.hh"
#include "glmount.hh"
#include "glforest.hh"
#include "system.hh"

// dessine le système vu par une caméra : ciel, montagne, végétation et nuages
// toutes les méthodes sauf le constructeur demandent un contexte OpenGL ES 3 courant
class GLScene
{
public:
	explicit GLScene(const System* system);

	// l'angle de vue vertical de la projection, en degrés
	static constexpr float fovy = 75.0;

	void initGL();
	void resize(int width, int height);
	// view : du repère du monde (z vers le haut) à celui de la caméra
	void render(const Matrix4 &view);
	// recopie l'eau liquide du ciel dans le rendu des nuages, après chaque pas de la simulation
	void loadSky();

	// 0 : nuages en billboards ; sinon le nombre de tranches du rendu volumique
	int layerCount() const;
	void setLayerCount(int layerCount);
	void setVerbose(bool on);

private:
	const System* m_system;

	GLVolumic m_volumic;
	GLBillBoards m_bill;
	GLSkybox m_skybox;
	GLMount m_mount;
	GLForest m_forest;

	Matrix4 m_projection;
	bool m_verbose;
};

#endif
