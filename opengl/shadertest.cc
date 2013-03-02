#include <GL/glew.h>
#include "wx/wxprec.h"
#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif
#include "wx/glcanvas.h" // Pour combiner wxWidgets et OpenGL

#include <iostream>
using namespace std;

#include "shader.hh"
#include "cloud.hh"
#include "matrix4.hh"

class GUI : public wxApp
{
public:
  bool OnInit();
};

class GLView : public wxGLCanvas
{
public:
	GLView(wxWindow* parent
	   , wxSize  const& taille   = wxDefaultSize     
	   , wxPoint const& position = wxDefaultPosition
	   );

	virtual ~GLView() { delete prog; delete cloud; }

	void InitOpenGL();

protected:
	void Paint(wxPaintEvent& evenement);
	void OnSize(wxSizeEvent& evenement);
	void OnKeyDown(wxKeyEvent& evenement);
	void OnKeyUp(wxKeyEvent& evenement);
	void OnEnterWindow(wxMouseEvent& evenement) { SetFocus(); }
	void OnTimer(wxTimerEvent& event);
	void OnMouseMove(wxMouseEvent &event);
  
private:
	Shader *prog;
	Cloud *cloud;

	wxTimer* timer;
	static int TIMER_ID;
	
	float alpha;
	vec3 origin;
	vec3 r, f, u;
	enum class Key : uint { W=0x01, S=0x02, A=0x04, D=0x08
	                      , Q=0x10, E=0x20, R=0x40, F=0x80
	                      , UP=0x100, DWN=0x200, LEFT=0x400, RIGHT=0x800 };
	uint k;
	long lastx, lasty;
	int ignoreNextEvent;

DECLARE_EVENT_TABLE()
};

class Fenetre: public wxFrame
{
public:
	Fenetre( wxString const& titre 
		 , wxSize   const& taille   = wxDefaultSize
		 , wxPoint  const& position = wxDefaultPosition
		 , long            style    = wxDEFAULT_FRAME_STYLE
		 );

	virtual ~Fenetre() {}

protected:
	void OnExit(wxCommandEvent& event) { Close(true); }

	GLView* fogl;

DECLARE_EVENT_TABLE()
};

int GLView::TIMER_ID(12);

BEGIN_EVENT_TABLE(GLView, wxGLCanvas)
    EVT_PAINT(          GLView::Paint         )
    EVT_SIZE(           GLView::OnSize        )
    EVT_KEY_DOWN(       GLView::OnKeyDown     )
    EVT_KEY_UP(         GLView::OnKeyUp       )
    EVT_ENTER_WINDOW(   GLView::OnEnterWindow )
    EVT_TIMER(TIMER_ID, GLView::OnTimer       )
    EVT_MOTION(         GLView::OnMouseMove   )
END_EVENT_TABLE()

GLView::GLView( wxWindow*      parent
              , wxSize  const& taille
              , wxPoint const& position
              )
: wxGLCanvas(parent, wxID_ANY, position, taille, 
             wxSUNKEN_BORDER|wxFULL_REPAINT_ON_RESIZE , wxT(""))
, timer(new wxTimer(this, TIMER_ID))
, prog(0)
, cloud(0)
, origin(5.0, 0.0, 0.0)
, r(0.0, 1.0, 0.0), f(-1.0, 0.0, 0.0), u(0.0, 0.0, 1.0)
, k(0)
{
	ignoreNextEvent = 0;
	//SetCursor(wxCursor(wxCURSOR_BLANK));
}

void GLView::Paint(wxPaintEvent&)
{
	if (!GetContext()) return;
	if (!prog || !cloud) return;

	SetCurrent();



	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	gluLookAt(origin.x, origin.y, origin.z
			, origin.x + f.x, origin.y + f.y, origin.z + f.z
			, u.x, u.y, u.z);
	





	glEnable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	prog->bind();
	glBegin(GL_QUADS);
	glColor4d(0.0, 1.0, 1.0, 0.95); // turquoise (cyan=bleu+vert)
	glVertex3d(-0.5,-0.5,-0.5); glVertex3d(-0.5, 0.5,-0.5);
	glVertex3d( 0.5, 0.5,-0.5); glVertex3d( 0.5,-0.5,-0.5);

	glColor4d(1.0, 0.0, 1.0, 0.95); // violet (magenta=rouge+bleu)
	glVertex3d( 0.5, 0.5, 0.5); glVertex3d( 0.5, 0.5,-0.5);
	glVertex3d(-0.5, 0.5,-0.5); glVertex3d(-0.5, 0.5, 0.5);

	glColor4d(1.0, 0.0, 0.0, 0.95); // rouge
	glVertex3d(-0.5,-0.5,-0.5); glVertex3d( 0.5,-0.5,-0.5);
	glVertex3d( 0.5,-0.5, 0.5); glVertex3d(-0.5,-0.5, 0.5);

	glColor4d(1.0, 1.0, 0.0, 0.95); // jaune (=rouge+vert)
	glVertex3d( 0.5, 0.5, 0.5); glVertex3d( 0.5,-0.5, 0.5);
	glVertex3d( 0.5,-0.5,-0.5); glVertex3d( 0.5, 0.5,-0.5);

	glColor4d(0.5, 0.5, 0.5, 0.95); // blanc (=rouge+vert+bleu)
	glVertex3d(-0.5,-0.5,-0.5); glVertex3d(-0.5,-0.5, 0.5);
	glVertex3d(-0.5, 0.5, 0.5); glVertex3d(-0.5, 0.5,-0.5);

	glColor4d(0.0, 0.0, 1.0, 0.95); // bleu
	glVertex3d( 0.5, 0.5, 0.5); glVertex3d(-0.5, 0.5, 0.5);
	glVertex3d(-0.5,-0.5, 0.5); glVertex3d( 0.5,-0.5, 0.5);
	glEnd();
	prog->release();
	





	cloud->draw();





	glFlush();
	SwapBuffers();
}

void GLView::OnSize(wxSizeEvent& event)
{
	wxGLCanvas::OnSize(event);

	if (GetContext()) {
		int w, h;
		GetClientSize(&w, &h);
		SetCurrent();
		glViewport(0, 0, (GLint) w, (GLint) h);

		glMatrixMode(GL_PROJECTION);
		glLoadIdentity();
		gluPerspective(75.0, 1.0*w/h, 0.01, 1000);
	} 
}

void GLView::OnKeyDown( wxKeyEvent& event )
{
	switch( event.GetKeyCode() ) {
	case WXK_LEFT: 
	k |= (uint)Key::LEFT;
	break;
	case WXK_RIGHT: 
	k |= (uint)Key::RIGHT;
	break;
	case WXK_UP: 
	k |= (uint)Key::UP;
	break;
	case WXK_DOWN: 
	k |= (uint)Key::DWN;
	break;

	case WXK_HOME:
	Refresh(false);
	break;

	case WXK_PAGEUP:
	Refresh(false);
	break;

	case WXK_PAGEDOWN:
	Refresh(false);
	break;
	
	case 'A':
	k |= (uint)Key::A;
	break;
	case 'D':
	k |= (uint)Key::D;
	break;
	case 'W':
	k |= (uint)Key::W;
	break;
	case 'S':
	k |= (uint)Key::S;
	break;
	case 'Q':
	k |= (uint)Key::Q;
	break;
	case 'E':
	k |= (uint)Key::E;
	break;
	case 'R':
	k |= (uint)Key::R;
	break;
	case 'F':
	k |= (uint)Key::F;
	break;

	case ' ':
	if (timer->IsRunning()) {
		timer->Stop();
	} else {
		timer->Start();
	}
	break;
	}

	event.Skip();
}

void GLView::OnKeyUp(wxKeyEvent& event)
{
	switch( event.GetKeyCode() ) {
	case WXK_LEFT: 
	k &= ~(uint)Key::LEFT;
	break;
	case WXK_RIGHT: 
	k &= ~(uint)Key::RIGHT;
	break;
	case WXK_UP: 
	k &= ~(uint)Key::UP;
	break;
	case WXK_DOWN: 
	k &= ~(uint)Key::DWN;
	break;
	case 'A':
	k &= ~(uint)Key::A;
	break;
	case 'D':
	k &= ~(uint)Key::D;
	break;
	case 'W':
	k &= ~(uint)Key::W;
	break;
	case 'S':
	k &= ~(uint)Key::S;
	break;
	case 'Q':
	k &= ~(uint)Key::Q;
	break;
	case 'E':
	k &= ~(uint)Key::E;
	break;
	case 'R':
	k &= ~(uint)Key::R;
	break;
	case 'F':
	k &= ~(uint)Key::F;
	break;
	}

	event.Skip();
}


static const GLchar *vsrc = GLSL(120,
void main(void)
{
	gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
	gl_FrontColor = gl_Color;
}
);

static const GLchar *fsrc = GLSL(120,
void main (void)
{
	gl_FragColor = gl_Color; // * clamp(abs(sin(gl_FragCoord.x * 0.1) * sin(gl_FragCoord.y * 0.1)), 0.0, 1.0);
}
); 

void GLView::InitOpenGL() 
{
	SetCurrent();
	glewInit();

	glClearColor(0.0, 0.0, 0.0, 1.0);

	prog = new Shader();
	prog->addVertexSourceCode(vsrc);
	prog->addFragmentSourceCode(fsrc);
	prog->link();
	
	cloud = new Cloud(200, 5.0);
	GLuint pixels[10][10][10];
	for (int x = 0; x < 10; ++x) {
		for (int y = 0; y < 10; ++y) {
			for (int z = 0; z < 10; ++z) {
				pixels[x][y][z] = 0x00FFFFFF;
				if ((x-5)*(x-5) + (y-5)*(y-5) + (z-5)*(z-5) < 10)
					pixels[x][y][z] += 0x01000000 * (rand() % 80);
			}
		}
	}
	cloud->loadTexture(10, 10, 10, 0.1, pixels);

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(75.0, 4.0/3.0, 0.01, 1000);

	timer->Start(20);
}

void GLView::OnTimer(wxTimerEvent& event)
{
	double speed = 0.05;
	double s = 0.017452406;
	double c = 0.999847695;

	if (k & (uint)Key::A) {
		origin -= speed * r;
	}
	if (k & (uint)Key::D) {
		origin += speed * r;
	}
	if (k & (uint)Key::W) {
		origin += speed * f;
	}
	if (k & (uint)Key::S) {
		origin -= speed * f;
	}
	if (k & (uint)Key::R) {
		origin += speed * u;
	}
	if (k & (uint)Key::F) {
		origin -= speed * u;
	}
	if (k & (uint)Key::Q) {
		vec3 t = s * u + c * r;
		u = c * u - s * r;
		r = t;
	}
	if (k & (uint)Key::E) {
		vec3 t = c * r - s * u;
		u = c * u + s * r;
		r = t;
	}
	if (k & (uint)Key::LEFT) {
		vec3 t = c * f - s * r;
		r = c * r + s * f;
		f = t;
	}
	if (k & (uint)Key::RIGHT) {
		vec3 t = c * f + s * r;
		r = c * r - s * f;
		f = t;
	}
	if (k & (uint)Key::UP) {
		vec3 t = c * f + s * u;
		u = c * u - s * f;
		f = t;
	}
	if (k & (uint)Key::DWN) {
		vec3 t = c * f - s * u;
		u = c * u + s * f;
		f = t;
	}
	
	if (k)
		Refresh(false);
}

void GLView::OnMouseMove(wxMouseEvent &event)
{
	event.Skip();

	int dx, dy;
		
	long x, y;
	event.GetPosition(&x, &y);
	
	dx = x - lastx; lastx = x;
	dy = y - lasty; lasty = y;

	if (event.LeftIsDown()) {
		cout << dx << ", " << dy << endl;
			
		vec3 rot = - dx * u - dy * r;
		Matrix4 m;
		m.rotate(rot.length() * 0.1, rot.x, rot.y, rot.z);
		u = m * u;
		r = m * r;
		f = m * f;
		Refresh(false);
	}
	if (event.RightIsDown()) {
		float s = sinf(0.01 * dx);
		float c = cosf(0.01 * dx);
		vec3 tmp = c * u + s * r;
		r = c * r - s * u;
		u = tmp;
		Refresh(false);
	}
/*	{
		int w, h;
		GetSize(&w, &h);
		WarpPointer(w / 2, h / 2);
		ignoreNextEvent += 5;
	}*/
}

BEGIN_EVENT_TABLE(Fenetre, wxFrame)
    EVT_MENU( wxID_EXIT, Fenetre::OnExit )
END_EVENT_TABLE()

Fenetre::Fenetre( wxString const& titre 
                , wxSize   const& taille
                , wxPoint  const& position
                , long            style
                )
: wxFrame(0, wxID_ANY, titre, position, taille, style)
, fogl(new GLView(this))
{
	// Barre de menu
	wxMenu* winMenu = new wxMenu;
	winMenu->Append(wxID_EXIT, wxT("&Close"));

	wxMenuBar* menuBar = new wxMenuBar;
	menuBar->Append(winMenu, wxT("&Window"));

	SetMenuBar(menuBar);

	// Affiche (montre) la fenetre
	Show(true);

	// Initialise OpenGL
	fogl->InitOpenGL();
}

bool GUI::OnInit()
{
	// Crée la fenêtre principale
	Fenetre* f = new Fenetre(wxT("Simulation temps reel"),
					         wxSize(800, 600));
	SetTopWindow(f);

	cout << "version opengl : " << glGetString(GL_VERSION) << endl;
	cout << "version glsl : " << glGetString(GL_SHADING_LANGUAGE_VERSION) << endl;

	return (f != 0);
}

IMPLEMENT_APP(GUI)
