#include "glscene.hh"
#include "sky30.hh"
#include "oasisday.hh"
#include <algorithm>
#include <chrono>
#include <iostream>
using namespace std;

namespace {
const float fovy = 75.0;

float clamp(float x, float min, float max)
{
	return std::max(std::min(x, max), min);
}

float step(float x, float min, float max)
{
	return clamp((x - min) / (max - min), 0.0, 1.0);
}

// une composante de couleur sur un octet, x dans [0, 1]
GLuint channel(float x)
{
	return GLuint(255.0f * x);
}

// mesure la durée d'une étape du rendu quand verbose est vrai
class Stopwatch
{
public:
	Stopwatch(bool verbose, const char *name) : m_verbose(verbose), m_name(name), m_start(chrono::steady_clock::now()) {}
	~Stopwatch()
	{
		if (m_verbose)
			cout << m_name << ": " << chrono::duration<double, milli>(chrono::steady_clock::now() - m_start).count() << "ms" << endl;
	}
private:
	bool m_verbose;
	const char *m_name;
	chrono::steady_clock::time_point m_start;
};
}

GLScene::GLScene(const System* system)
	: m_system(system)
	, m_verbose(false)
{
}

void GLScene::initGL()
{
	cout << "OpenGL Initialisation .................." << flush;

	glClearColor(0.0, 0.0, 0.0, 1.0);

	int radius = std::max(std::max(m_system->nx(), m_system->ny()), m_system->nz());

	m_volumic.setSize(m_system->nx(), m_system->ny(), m_system->nz());
	m_volumic.init();
	m_volumic.setVision(4.0, 2.0 * radius);

	m_bill.init(1.0, 1.0);

	loadSky();

	m_skybox.init();
	m_skybox.loadTexture(0, oasisday_right_jpg_size, oasisday_right_jpg);
	m_skybox.loadTexture(1, oasisday_left_jpg_size, oasisday_left_jpg);
	m_skybox.loadTexture(2, oasisday_top_jpg_size, oasisday_top_jpg);
	m_skybox.loadTexture(3, negy_jpg_size, negy_jpg);
	m_skybox.loadTexture(4, oasisday_front_jpg_size, oasisday_front_jpg);
	m_skybox.loadTexture(5, oasisday_back_jpg_size, oasisday_back_jpg);

	m_mount.init(m_system->mount(), m_system->ground(), -m_system->nx() / 2.0, -m_system->ny() / 2.0, 2.0 * m_system->nx(), 2.0 * m_system->ny());

	m_forest.init();

	cout << "ok" << endl;
}

void GLScene::resize(int width, int height)
{
	const float aspect = float(width) / float(height ? height : 1);
	glViewport(0, 0, width, height);
	m_projection = Matrix4::perspective(fovy, aspect, 0.01, 1000);
	m_volumic.setField(fovy, aspect);
}

void GLScene::render(const Matrix4 &view)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	const Matrix4 viewProjection = m_projection * view;

	{
		Stopwatch watch(m_verbose, "skybox");
		m_skybox.draw(m_projection, view * Matrix4::rotate(90.0, 1.0, 0.0, 0.0));
	}
	{
		Stopwatch watch(m_verbose, "mount");
		m_mount.draw(viewProjection);
	}
	{
		Stopwatch watch(m_verbose, "vege");
		m_forest.draw(viewProjection, m_system->forest(), m_system->mount());
	}
	{
		Stopwatch watch(m_verbose, "clouds");
		if (m_volumic.layerCount() == 0)
			m_bill.draw(m_projection, view);
		else
			m_volumic.draw(m_projection, view);
	}
}

int GLScene::layerCount() const
{
	return m_volumic.layerCount();
}

void GLScene::setLayerCount(int layerCount)
{
	// le rendu change de nature : les nuages sont recopiés pour le nouveau
	m_volumic.setLayerCount(layerCount);
	loadSky();
}

void GLScene::setVerbose(bool on)
{
	m_verbose = on;
}

void GLScene::loadSky()
{
	m_bill.clear();
	for (int i = 0; i < m_system->nx(); ++i) {
	for (int j = 0; j < m_system->ny(); ++j) {
	for (int k = 0; k < m_system->nz(); ++k) {
		const double liquid = m_system->sky().liquidState(i, j, k);
		if (m_volumic.layerCount() > 0) {
			// blanc opaque dès que l'eau se condense, de plus en plus sombre avec l'eau liquide
			const GLuint alpha = channel(step(liquid, 1.0, 1.02));
			const GLuint grey = 0xFF - channel(step(liquid, 0.6, 2.0));
			m_volumic.setVoxel(i, j, k, alpha << 24 | grey << 16 | grey << 8 | grey); // ABGR
		} else {
			if (liquid > 1.0) {
				m_bill.addBillBoard(GLBillBoard(i, j, k, step(liquid, 0.9, 1.1)));
			}
		}
	}}}
}
