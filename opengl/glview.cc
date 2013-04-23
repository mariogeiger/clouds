#include "glview.hh"
#include "gltexture.hh"
#include "rsc.hh"
#include "sky30.hh"
#include <wx/mstream.h>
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

GLView::GLView(wxFrame* parent, int* args)
	: wxGLCanvas(parent, wxID_ANY, args, wxDefaultPosition, wxDefaultSize, wxFULL_REPAINT_ON_RESIZE)
	, _context(nullptr)
	, _timer(new wxTimer(this, TIMER_ID))
	, _prog(new GLShader())
	, _cloud(new GLCloud())
	, _skybox(new GLSkybox())
	, _pressed(0x0)
	, _origin(0.0, 0.0, 0.0)
	, _right(1.0, 0.0, 0.0)
	, _forward(0.0, 1.0, 0.0)
	, _up(0.0, 0.0, 1.0)
{
	MountSimple m1(15.0, 15.0, 18.0, 5.0, 10.0);
	MountRange r1;
	{
		MountSimple m2(2.0, 22.0, 12.0, 12.0, 3.0);
		MountSimple m3(20.0, 2.0, 15.0, 8.0, 4.0);
		r1.addMount(std::move(m2));
		r1.addMount(std::move(m3));
	}
	_mount.addMount(std::move(m1));
	_mount.addMount(std::move(r1));
}

GLView::~GLView()
{
	delete _prog;
	delete _cloud;
	delete _skybox;
	if (_context)
		delete _context;
}

// ------------------------- GLSL shaders ------------------------------
static const GLchar *vsrc = GLSL(120,
varying float z;
void main(void)
{
	z = gl_Vertex.z;
	gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
	gl_FrontColor = gl_Color;
	gl_TexCoord[0] = gl_MultiTexCoord0;
}
);

static const GLchar *fsrc = GLSL(120,
varying float z;
uniform sampler2D tex0;
uniform sampler2D tex1;
void main (void)
{
	gl_FragColor = 0.6 * gl_Color + 0.4 * texture2D(tex0, gl_TexCoord[0].st) + 0.4 * texture2D(tex1, gl_TexCoord[0].st);
	gl_FragColor = vec4(sin(z)*sin(z), sin(1.2*z)*sin(1.2*z), sin(1.4*z)*sin(1.4*z), 1.0);
}
); 

void GLView::initGL()
{
	_context = new wxGLContext(this);
	SetCurrent(*_context);
	glewInit();
	
	//cout << "opengl : " << glGetString(GL_VERSION) << endl;
	//cout << "glsl : " << glGetString(GL_SHADING_LANGUAGE_VERSION) << endl;
	//cout << "exts : " << glGetString(GL_EXTENSIONS) << endl;

	glClearColor(0.0, 0.0, 0.0, 1.0);
	
	_prog->init();
	_prog->addVertexSourceCode(vsrc);
	_prog->addFragmentSourceCode(fsrc);
	_prog->link();
	
	// Texture 1
	glGenTextures(1, &_tex1);
	glBindTexture(GL_TEXTURE_2D, _tex1);
	GLubyte data[8][8][4];
	for (int x = 0; x < 8; ++x)
		for (int y = 0; y < 8; ++y) {
			data[x][y][0] = rand() % 256;
			data[x][y][1] = rand() % 256;
			data[x][y][2] = 255;
			data[x][y][3] = 255;
		}
	glTexImage2D(GL_TEXTURE_2D, 0, 4, 8, 8, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); // GL_LINEAR
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); // GL_LINEAR
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);	

	// Texture 2
	glGenTextures(1, &_tex2);
	glBindTexture(GL_TEXTURE_2D, _tex2);
	wxMemoryInputStream input(posy_jpg, posy_jpg_size);
	GLTexture::loadTexture(input, GL_TEXTURE_2D, GLTexture::InvertedY | GLTexture::LinearFiltering | GLTexture::Mipmap);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);	
	
	_prog->bind();
	_prog->setUniformValue("tex0", 0);
	_prog->setUniformValue("tex1", 1);
	_prog->release();
	
	_cloud->setSize(16, 16, 16);
	for (int x = 0; x < 16; ++x) {
		for (int y = 0; y < 16; ++y) {
			for (int z = 0; z < 16; ++z) {
				GLuint voxel = 0x00000000; // ABGR
				if ((x-5)*(x-5) + (y-5)*(y-5) + (z-5)*(z-5) < 20) {
					voxel += (rand() % 0x100) * 0x01000000; // alpha
					voxel += (rand() % 0x001) * 0x00010000; // R
					voxel += (rand() % 0x001) * 0x00000100; // G
					voxel += (rand() % 0x100) * 0x00010101; // B
				}
				if (x == 15) voxel |= 0x200000FF;
				if (y == 15) voxel |= 0x2000FF00;
				if (z == 15) voxel |= 0x20FF0000;
				_cloud->setVoxel(x, y, z, voxel);
			}
		}
	}
	_cloud->init();
	_cloud->setVision(1.0, 5.0);
	_cloud->setLayerCount(50);
	_cloud->setLambda(0.2);
	
	_skybox->init();
	_skybox->loadTexture(0, posx_jpg_size, posx_jpg);
	_skybox->loadTexture(1, negx_jpg_size, negx_jpg);
	_skybox->loadTexture(2, posy_jpg_size, posy_jpg);
	_skybox->loadTexture(3, negy_jpg_size, negy_jpg);
	_skybox->loadTexture(4, posz_jpg_size, posz_jpg);
	_skybox->loadTexture(5, negz_jpg_size, negz_jpg);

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

void GLView::render(wxPaintEvent& evt)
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


	glEnable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	
	//glDisable(GL_TEXTURE_2D);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, _tex1);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, _tex2);

	_prog->bind();
/*	glBegin(GL_QUADS);

	glColor3f(1.0, 0.0, 0.0);
	glTexCoord2i(0,0);glVertex3i(-1,-1,-1);
	glTexCoord2i(1,0);glVertex3i(+1,-1,-1);
	glTexCoord2i(1,1);glVertex3i(+1,+1,-1); 
	glTexCoord2i(0,1);glVertex3i(-1,+1,-1);

	//1 face
	glColor3f(0.0, 1.0, 0.0);
	glTexCoord2i(0,0);glVertex3i(-1,-1,+1);
	glTexCoord2i(1,0);glVertex3i(+1,-1,+1); 
	glTexCoord2i(1,1);glVertex3i(+1,+1,+1); 
	glTexCoord2i(0,1);glVertex3i(-1,+1,+1);

	//2 faces
	glColor3f(0.0, 0.0, 1.0);
	glTexCoord2i(0,0);glVertex3i(+1,-1,-1); 
	glTexCoord2i(1,0);glVertex3i(+1,-1,+1);
	glTexCoord2i(1,1);glVertex3i(+1,+1,+1);
	glTexCoord2i(0,1);glVertex3i(+1,+1,-1);

	//3 faces
	glColor3f(1.0, 1.0, 0.0);
	glTexCoord2i(0,0);glVertex3i(-1,-1,-1); 
	glTexCoord2i(1,0);glVertex3i(-1,-1,+1); 
	glTexCoord2i(1,1);glVertex3i(-1,+1,+1);
	glTexCoord2i(0,1);glVertex3i(-1,+1,-1);

	//4 faces
	glColor3f(0.0, 1.0, 1.0);
	glTexCoord2i(1,0);glVertex3i(-1,+1,-1); 
	glTexCoord2i(1,1);glVertex3i(+1,+1,-1); 
	glTexCoord2i(0,1);glVertex3i(+1,+1,+1);
	glTexCoord2i(0,0);glVertex3i(-1,+1,+1);

	//5 faces
	glColor3f(1.0, 0.0, 1.0);
	glTexCoord2i(1,0);glVertex3i(-1,-1,+1);
	glTexCoord2i(1,1);glVertex3i(+1,-1,+1);
	glTexCoord2i(0,1);glVertex3i(+1,-1,-1);
	glTexCoord2i(0,0);glVertex3i(-1,-1,-1);
	glEnd();
*/
	glBegin(GL_QUADS);
	for (int i = 0; i < 30; ++i) {
		for (int j = 0; j < 30; ++j) {
			glTexCoord2i(1,0); glVertex3f(i,   j,   _mount.alt(i,   j));
			glTexCoord2i(1,1); glVertex3f(i+1, j,   _mount.alt(i+1, j));
			glTexCoord2i(0,1); glVertex3f(i+1, j+1, _mount.alt(i+1, j+1));
			glTexCoord2i(0,0); glVertex3f(i,   j+1, _mount.alt(i,   j+1));
		}
	}
	glEnd();
	_prog->release();
	glDisable(GL_TEXTURE_2D);

	_cloud->draw();

	glFlush();
	SwapBuffers();
}

// EVENTS
void GLView::timerElapsed(wxTimerEvent& event)
{
	float speed = 0.05 / 20 * event.GetInterval();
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
		m.rotate(rot.length() * 0.1, rot.x(), rot.y(), rot.z());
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
