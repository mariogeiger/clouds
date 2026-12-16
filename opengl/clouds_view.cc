// clouds_view : la simulation en 3D, dans une fenêtre SDL2 ou dans le canvas d'une page web
#include "glscene.hh"
#include "system.hh"
#include "parser.hh"
#include <SDL.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>

using namespace std;

namespace {

const char *usage =
	"usage: clouds_view [-h] [-l layers] [-b] [-f] [-v] file.xml\n"
	"  -h, --help          displays help on the command line parameters\n"
	"  -l, --layers N      number of layers for the clouds (volumic rendering)\n"
	"  -b, --billboards    use billboards to render clouds (default)\n"
	"  -f, --fullscreen    switch window fullscreen\n"
	"  -v, --verbose       prints the duration of each step\n"
	"\n"
	"  W,A,S,D,R,F move the camera, Q,E turn it, K,L remove or add a layer of the clouds;\n"
	"  drag with the left button to turn the camera, with the right button to roll it.\n";

struct Options
{
	string xmlFile;
	long layerCount = 0;
	bool fullScreen = false;
	bool verbose = false;
};

// retourne false après avoir affiché l'aide ou l'erreur
bool parseArguments(int argc, char *argv[], Options &options)
{
	for (int i = 1; i < argc; ++i) {
		const string arg = argv[i];
		if (arg == "-h" || arg == "--help") {
			cout << usage;
			return false;
		} else if (arg == "-l" || arg == "--layers") {
			char *end = nullptr;
			options.layerCount = i + 1 < argc ? strtol(argv[++i], &end, 10) : -1;
			if (end == nullptr || *end != '\0' || options.layerCount < 0) {
				cerr << "option 'layers' must be a nonnegative number" << endl;
				return false;
			}
		} else if (arg == "-b" || arg == "--billboards") {
			options.layerCount = 0;
		} else if (arg == "-f" || arg == "--fullscreen") {
			options.fullScreen = true;
		} else if (arg == "-v" || arg == "--verbose") {
			options.verbose = true;
		} else if (options.xmlFile.empty() && arg[0] != '-') {
			options.xmlFile = arg;
		} else {
			cerr << "unexpected argument '" << arg << "'\n" << usage;
			return false;
		}
	}
	if (options.xmlFile.empty()) {
		cerr << usage;
		return false;
	}
	return true;
}

// la fenêtre : la caméra suit le clavier et la souris, la simulation avance toutes les 150 ms
class Viewer
{
public:
	Viewer(SDL_Window *window, System *system, GLScene *scene, bool verbose)
		: m_window(window)
		, m_system(system)
		, m_scene(scene)
		, m_verbose(verbose)
		, m_running(true)
		, m_last(SDL_GetPerformanceCounter())
		, m_simulationClock(0.0)
	{
		// au sud du domaine, en hauteur, face au vent qui monte sur la montagne
		const float nx = system->nx(), ny = system->ny(), nz = system->nz();
		m_view = Matrix4::lookAt(Vec3f(0.5 * nx, -0.75 * ny, 0.6 * nz), Vec3f(0.5 * nx, 0.5 * ny, 0.2 * nz), Vec3f(0.0, 0.0, 1.0));
		resized();
	}

	bool running() const { return m_running; }

	// une image : les événements, la caméra, la simulation, le rendu
	void frame()
	{
		const Uint64 now = SDL_GetPerformanceCounter();
		const double elapsed = double(now - m_last) / SDL_GetPerformanceFrequency(); // secondes
		m_last = now;

		SDL_Event event;
		while (SDL_PollEvent(&event))
			handle(event);

		move(elapsed);

		m_simulationClock += elapsed;
		if (m_simulationClock >= simulationStep) {
			// une simulation trop lente saute des pas au lieu de les accumuler
			m_simulationClock = fmod(m_simulationClock, simulationStep);
			const Uint64 t1 = SDL_GetPerformanceCounter();
			m_system->evolve(simulationStep);
			const Uint64 t2 = SDL_GetPerformanceCounter();
			if (m_verbose)
				cout << "simulation: " << 1000.0 * double(t2 - t1) / SDL_GetPerformanceFrequency() << "ms" << endl;
			m_scene->loadSky();
		}

		m_scene->render(m_view);
		SDL_GL_SwapWindow(m_window);
	}

private:
	static constexpr double simulationStep = 0.150; // secondes, de temps réel et de temps simulé

	void resized()
	{
		int width, height;
		SDL_GL_GetDrawableSize(m_window, &width, &height);
		m_scene->resize(width, height);
	}

	void handle(const SDL_Event &event)
	{
		switch (event.type) {
		case SDL_QUIT:
			m_running = false;
			break;
		case SDL_WINDOWEVENT:
			if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
				resized();
			break;
		case SDL_MOUSEMOTION: {
			const float dx = event.motion.xrel;
			const float dy = event.motion.yrel;
			if ((event.motion.state & SDL_BUTTON_LMASK) && (dx != 0.0f || dy != 0.0f))
				m_view = Matrix4::rotate(std::sqrt(dx*dx + dy*dy) * 0.2, dy, dx, 0.0) * m_view;
			if (event.motion.state & SDL_BUTTON_RMASK)
				m_view = Matrix4::rotate(dx * 0.2, 0.0, 0.0, 1.0) * m_view;
			break;
		}
		case SDL_KEYDOWN:
			if (event.key.keysym.scancode == SDL_SCANCODE_L) {
				m_scene->setLayerCount(m_scene->layerCount() + 1);
				cout << "the layer count was increased : " << m_scene->layerCount() << endl;
			} else if (event.key.keysym.scancode == SDL_SCANCODE_K && m_scene->layerCount() > 0) {
				m_scene->setLayerCount(m_scene->layerCount() - 1);
				cout << "the layer count was reduced : " << m_scene->layerCount() << endl;
			} else if (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE) {
				m_running = false;
			}
			break;
		}
	}

	// déplace la caméra selon les touches enfoncées : une unité, ou 5 degrés, toutes les 40 ms
	void move(double elapsed)
	{
		const Uint8 *keys = SDL_GetKeyboardState(nullptr);
		const float speed = elapsed / 0.040;
		if (keys[SDL_SCANCODE_A])
			m_view = Matrix4::translate(speed, 0.0, 0.0) * m_view;
		if (keys[SDL_SCANCODE_D])
			m_view = Matrix4::translate(-speed, 0.0, 0.0) * m_view;
		if (keys[SDL_SCANCODE_W])
			m_view = Matrix4::translate(0.0, 0.0, speed) * m_view;
		if (keys[SDL_SCANCODE_S])
			m_view = Matrix4::translate(0.0, 0.0, -speed) * m_view;
		if (keys[SDL_SCANCODE_R])
			m_view = Matrix4::translate(0.0, -speed, 0.0) * m_view;
		if (keys[SDL_SCANCODE_F])
			m_view = Matrix4::translate(0.0, speed, 0.0) * m_view;
		if (keys[SDL_SCANCODE_Q])
			m_view = Matrix4::rotate(-speed * 5.0, 0.0, 0.0, 1.0) * m_view;
		if (keys[SDL_SCANCODE_E])
			m_view = Matrix4::rotate(speed * 5.0, 0.0, 0.0, 1.0) * m_view;
	}

	SDL_Window *m_window;
	System *m_system;
	GLScene *m_scene;
	bool m_verbose;
	bool m_running;
	Matrix4 m_view;
	Uint64 m_last;
	double m_simulationClock;
};

#ifdef __EMSCRIPTEN__
void frame(void *viewer)
{
	static_cast<Viewer *>(viewer)->frame();
}
#endif
}

int main(int argc, char *argv[])
{
	Options options;
	if (!parseArguments(argc, argv, options))
		return EXIT_FAILURE;

	System system;
	Parser parser(&system);
	if (!parser.parse(options.xmlFile))
		return EXIT_FAILURE;

	system.init(true);

	cout << "SDL Initialisation ....................." << flush;
	if (SDL_Init(SDL_INIT_VIDEO) != 0) {
		cerr << "SDL_Init: " << SDL_GetError() << endl;
		return EXIT_FAILURE;
	}
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

	int width = 500, height = 500;
#ifdef __EMSCRIPTEN__
	// le canvas remplit la page
	width = EM_ASM_INT({ return window.innerWidth; });
	height = EM_ASM_INT({ return window.innerHeight; });
#endif
	Uint32 flags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI;
	if (options.fullScreen)
		flags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
	SDL_Window *window = SDL_CreateWindow("clouds", 50, 50, width, height, flags);
	SDL_GLContext context = window ? SDL_GL_CreateContext(window) : nullptr;
	if (!context) {
		cerr << "OpenGL ES 3: " << SDL_GetError() << endl;
		return EXIT_FAILURE;
	}
	SDL_GL_SetSwapInterval(1);
	cout << "ok" << endl;

	{
		// la scène libère ses objets OpenGL avant le contexte
		GLScene scene(&system);
		scene.setVerbose(options.verbose);
		scene.initGL();
		scene.setLayerCount(options.layerCount);

		Viewer viewer(window, &system, &scene, options.verbose);
#ifdef __EMSCRIPTEN__
		EM_ASM({ if (Module.onSceneReady) Module.onSceneReady(); });
		// ne revient jamais : system, scene et viewer restent vivants
		emscripten_set_main_loop_arg(frame, &viewer, 0, true);
#else
		while (viewer.running())
			viewer.frame();
#endif
	}

	SDL_GL_DeleteContext(context);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return EXIT_SUCCESS;
}
