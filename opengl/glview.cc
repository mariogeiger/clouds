#include "glview.hh"
#include "sky30.hh"
#include <iostream>
using namespace std;

int GLView::TIMER_ID(12);

BEGIN_EVENT_TABLE(GLView, wxGLCanvas)
EVT_TIMER(TIMER_ID, GLView::timerElapsed)
EVT_MOTION(GLView::mouseMoved)
EVT_SIZE(GLView::resized)
EVT_KEY_DOWN(GLView::keyPressed)
EVT_KEY_UP(GLView::keyReleased)
EVT_PAINT(GLView::render)
END_EVENT_TABLE()

GLView::GLView(System* system, wxFrame* parent, int* args)
	: wxGLCanvas(parent, wxID_ANY, args, wxDefaultPosition, wxDefaultSize, wxFULL_REPAINT_ON_RESIZE)
	, _system(system)
	, _context(nullptr)
	, _cloud(new GLCloud())
	, _skybox(new GLSkybox())
	, _mount(new GLMount())
	, _timer(new wxTimer(this, TIMER_ID))
	, _origin(0.0, 0.0, 10.0)
	, _right(1.0, 0.0, 0.0)
	, _forward(0.0, 1.0, 0.0)
	, _up(0.0, 0.0, 1.0)
	, _pressed(0x0)
{
}

GLView::~GLView()
{
	delete _mount;
	delete _cloud;
	delete _skybox;
	if (_context)
		delete _context;
}

void GLView::initGL()
{
	_context = new wxGLContext(this);
	SetCurrent(*_context);
	glewInit();
	
	//cout << "opengl : " << glGetString(GL_VERSION) << endl;
	//cout << "glsl : " << glGetString(GL_SHADING_LANGUAGE_VERSION) << endl;
	//cout << "exts : " << glGetString(GL_EXTENSIONS) << endl;

	glClearColor(0.0, 0.0, 0.0, 1.0);
	
	int radius = std::max(std::max(_system->nx(), _system->ny()), _system->nz());
	
	_cloud->setSize(_system->nx(), _system->ny(), _system->nz());
	_cloud->init();
	_cloud->setVision(4.0, 2.0 * radius);
	loadSky();

	_skybox->init();
	_skybox->loadTexture(0, posx_jpg_size, posx_jpg);
	_skybox->loadTexture(1, negx_jpg_size, negx_jpg);
	_skybox->loadTexture(2, posy_jpg_size, posy_jpg);
	_skybox->loadTexture(3, negy_jpg_size, negy_jpg);
	_skybox->loadTexture(4, posz_jpg_size, posz_jpg);
	_skybox->loadTexture(5, negz_jpg_size, negz_jpg);

	_mount->init(_system->mount(), -_system->nx() / 2.0, -_system->ny() / 2.0, 2 * _system->nx(), 2 * _system->ny());

	wxSizeEvent evt;
	resized(evt);
	_timer->Start(20);
}
	
void GLView::resized(wxSizeEvent& evt)
{
	wxGLCanvas::OnSize(evt);
	if (_context) {
		int w, h;
		GetClientSize(&w, &h);
		SetCurrent(*_context);
		glViewport(0, 0, (GLint)w, (GLint)h);

		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
		gluPerspective(75.0, float(w) / float(h?h:1), 0.01, 1000);
	}
}

void GLView::render(wxPaintEvent& )
{
	if (!_context) return;

	SetCurrent(*_context);


	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	gluLookAt(_origin.x(), _origin.y(), _origin.z()
			, _origin.x() + _forward.x()
			, _origin.y() + _forward.y()
			, _origin.z() + _forward.z()
			, _up.x(), _up.y(), _up.z());

	glPushMatrix();
	glRotatef(90.0, 1.0, 0.0, 0.0);
	_skybox->draw();
	glPopMatrix();

/*
	glEnable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	
	glColor3f(0.0, 0.0, 1.0);
	glBegin(GL_QUADS);
	glTexCoord2i(1,0);glVertex3f(-1000, -1000, +0.1);
	glTexCoord2i(1,1);glVertex3f(+1000, -1000, +0.1);
	glTexCoord2i(0,1);glVertex3f(+1000, +1000, +0.1);
	glTexCoord2i(0,0);glVertex3f(-1000, +1000, +0.1);
	glEnd();
*/
	_mount->draw();

	_cloud->draw();

	glFlush();
	SwapBuffers();
}

// EVENTS
void GLView::timerElapsed(wxTimerEvent& event)
{
	float speed = 0.5 / 20 * event.GetInterval();
	float s = 0.017452406;
	float c = 0.999847695;

	if (_pressed & (uint)Key::A) {
		_origin -= speed * _right;
	}
	if (_pressed & (uint)Key::D) {
		_origin += speed * _right;
	}
	if (_pressed & (uint)Key::W) {
		_origin += speed * _forward;
	}
	if (_pressed & (uint)Key::S) {
		_origin -= speed * _forward;
	}
	if (_pressed & (uint)Key::R) {
		_origin += speed * _up;
	}
	if (_pressed & (uint)Key::F) {
		_origin -= speed * _up;
	}
	if (_pressed & (uint)Key::Q) {
		Vec3f tmp = c * _right + s * _up;
		_up = c * _up - s * _right;
		_right = tmp;
	}
	if (_pressed & (uint)Key::E) {
		Vec3f tmp = c * _right - s * _up;
		_up = c * _up + s * _right;
		_right = tmp;
	}

	if (_pressed)
		Refresh(false);
}

void GLView::mouseMoved(wxMouseEvent& event)
{
	int dx, dy;
		
	long x, y;
	event.GetPosition(&x, &y);
	
	dx = x - _mouseLastX; 
	_mouseLastX = x;
	dy = y - _mouseLastY; 
	_mouseLastY = y;

	if (event.LeftIsDown()) {
		Vec3f rot = - (float)dx * _up - (float)dy * _right;
		Matrix4 m;
		m.rotate(rot.length() * 0.2, rot.x(), rot.y(), rot.z());
		_up = m * _up;
		_right = m * _right;
		_forward = m * _forward;
		Refresh(false);
	}
	if (event.RightIsDown()) {
		float s = sinf(0.01 * dx);
		float c = cosf(0.01 * dx);
		Vec3f tmp = c * _up + s * _right;
		_right = c * _right - s * _up;
		_up = tmp;
		Refresh(false);
	}
	event.Skip();
}

void GLView::keyPressed(wxKeyEvent& event)
{
	switch(event.GetKeyCode()) {
	case 'A':
		_pressed |= (uint)Key::A;
		break;
	case 'D':
		_pressed |= (uint)Key::D;
		break;
	case 'W':
		_pressed |= (uint)Key::W;
		break;
	case 'S':
		_pressed |= (uint)Key::S;
		break;
	case 'Q':
		_pressed |= (uint)Key::Q;
		break;
	case 'E':
		_pressed |= (uint)Key::E;
		break;
	case 'R':
		_pressed |= (uint)Key::R;
		break;
	case 'F':
		_pressed |= (uint)Key::F;
		break;
	case ' ':
		_system->evolve();
		loadSky();
		Refresh(false);
		break;
	case 'L':
		_cloud->setLayerCount(_cloud->layerCount() + 1);
		cout << "the layer count was increased : " << _cloud->layerCount() << endl;
		Refresh(false);
		break;
	case 'K':
		_cloud->setLayerCount(_cloud->layerCount() - 1);
		cout << "the layer count was reduced : " << _cloud->layerCount() << endl;
		Refresh(false);
		break;
	}

	event.Skip();
}

void GLView::keyReleased(wxKeyEvent& event)
{
	switch(event.GetKeyCode()) {
	case 'A':
		_pressed &= ~(uint)Key::A;
		break;
	case 'D':
		_pressed &= ~(uint)Key::D;
		break;
	case 'W':
		_pressed &= ~(uint)Key::W;
		break;
	case 'S':
		_pressed &= ~(uint)Key::S;
		break;
	case 'Q':
		_pressed &= ~(uint)Key::Q;
		break;
	case 'E':
		_pressed &= ~(uint)Key::E;
		break;
	case 'R':
		_pressed &= ~(uint)Key::R;
		break;
	case 'F':
		_pressed &= ~(uint)Key::F;
		break;
	}

	event.Skip();
}

void GLView::setLayerCount(long layerCount)
{
	_cloud->setLayerCount(static_cast<int>(layerCount));
}

namespace {
float clamp(float x, float min, float max)
{
	return std::max(std::min(x, max), min);
}

float step(float x, float min, float max)
{
	return clamp((x - min) / (max - min), 0.0, 1.0);
}
}

void GLView::loadSky()
{
	for (int i = 0; i < _system->nx(); ++i) {
	for (int j = 0; j < _system->ny(); ++j) {
	for (int k = 0; k < _system->nz(); ++k) {
		GLuint voxel = 0x00FFFFFF; // ABGR
		float alpha = step(_system->sky().at(i, j, k).liquidState(), 0.99, 1.02);
		voxel += int(0xFF000000 * alpha) & 0xFF000000;
		
		float wet = step(_system->sky().at(i, j, k).liquidState(), 0.6, 1.5);
		voxel -= int(0x000000FF * wet) & 0x000000FF;
		voxel -= int(0x0000FF00 * wet) & 0x0000FF00;
		voxel -= int(0x00FF0000 * wet) & 0x00FF0000;
		_cloud->setVoxel(i, j, k, voxel);
	}}}
}
