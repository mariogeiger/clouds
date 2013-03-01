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
	void OnEnterWindow(wxMouseEvent& evenement) { SetFocus(); }
	void OnTimer(wxTimerEvent& event);
  
private:
	Shader *prog;
	Cloud *cloud;

	wxTimer* timer;
	static int TIMER_ID;
	
	float alpha;
	float ox, oy, oz;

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
    EVT_ENTER_WINDOW(   GLView::OnEnterWindow )
    EVT_TIMER(TIMER_ID, GLView::OnTimer       )
END_EVENT_TABLE()

GLView::GLView( wxWindow*      parent
              , wxSize  const& taille
              , wxPoint const& position
              )
: wxGLCanvas(parent, wxID_ANY, position, taille, 
             wxSUNKEN_BORDER|wxFULL_REPAINT_ON_RESIZE , wxT(""))
, timer(new wxTimer(this, TIMER_ID))
{ prog = 0; cloud = 0; ox = -2.0; oy = oz = 0.0; }

void GLView::Paint(wxPaintEvent&)
{
	if (!GetContext()) return;
	if (!prog || !cloud) return;

	SetCurrent();

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	gluLookAt(ox, oy, oz,
			   0.0, 0.0, 0.0,
			   0.0, 0.0, 1.0);

	//glTranslatef(2.0, 0.0, 0.0);
	glRotatef(alpha, 0.0, 0.0, 1.0);
	
	prog->bind();
	glBegin(GL_QUADS);
	glColor4d(0.0, 0.0, 1.0, 0.5); // bleu
	glVertex3d( 0.5, 0.5, 0.5); glVertex3d(-0.5, 0.5, 0.5);
	glVertex3d(-0.5,-0.5, 0.5); glVertex3d( 0.5,-0.5, 0.5);

	glColor4d(0.0, 1.0, 1.0, 0.5); // turquoise (cyan=bleu+vert)
	glVertex3d(-0.5,-0.5,-0.5); glVertex3d(-0.5, 0.5,-0.5);
	glVertex3d( 0.5, 0.5,-0.5); glVertex3d( 0.5,-0.5,-0.5);

	glColor4d(1.0, 0.0, 1.0, 0.5); // violet (magenta=rouge+bleu)
	glVertex3d( 0.5, 0.5, 0.5); glVertex3d( 0.5, 0.5,-0.5);
	glVertex3d(-0.5, 0.5,-0.5); glVertex3d(-0.5, 0.5, 0.5);

	glColor4d(1.0, 0.0, 0.0, 0.5); // rouge
	glVertex3d(-0.5,-0.5,-0.5); glVertex3d( 0.5,-0.5,-0.5);
	glVertex3d( 0.5,-0.5, 0.5); glVertex3d(-0.5,-0.5, 0.5);

	glColor4d(1.0, 1.0, 0.0, 0.5); // jaune (=rouge+vert)
	glVertex3d( 0.5, 0.5, 0.5); glVertex3d( 0.5,-0.5, 0.5);
	glVertex3d( 0.5,-0.5,-0.5); glVertex3d( 0.5, 0.5,-0.5);

	glColor4d(1.0, 1.0, 1.0, 0.5); // blanc (=rouge+vert+bleu)
	glVertex3d(-0.5,-0.5,-0.5); glVertex3d(-0.5,-0.5, 0.5);
	glVertex3d(-0.5, 0.5, 0.5); glVertex3d(-0.5, 0.5,-0.5);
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
		gluPerspective(75.0, 1.0*w/h, 0.1, 1000);
	} 
}

void GLView::OnKeyDown( wxKeyEvent& event )
{
	switch( event.GetKeyCode() ) {
	case WXK_LEFT: 
	oy -= 0.1;
	Refresh(false);
	break;

	case WXK_RIGHT: 
	oy += 0.1;
	Refresh(false);
	break;

	case WXK_UP: 
	oz += 0.1;
	Refresh(false);
	break;

	case WXK_DOWN: 
	oz -= 0.1;
	Refresh(false);
	break;

	case WXK_HOME:
	Refresh(false);
	break;

	case WXK_PAGEUP:
	ox -= 0.1;
	Refresh(false);
	break;

	case WXK_PAGEDOWN:
	ox += 0.1;
	Refresh(false);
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
	gl_FragColor = gl_Color * clamp(abs(sin(gl_FragCoord.x * 0.1) * sin(gl_FragCoord.y * 0.1)), 0.0, 1.0);
}
); 

void GLView::InitOpenGL() 
{
	SetCurrent();
	glewInit();

	glEnable(GL_DEPTH_TEST);   
	glEnable (GL_BLEND);
	glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glClearColor(0.0, 0.0, 0.0, 1.0);

	prog = new Shader();
	prog->addVertexSourceCode(vsrc);
	prog->addFragmentSourceCode(fsrc);
	prog->link();
	
	cloud = new Cloud(100, 10.0);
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
    gluPerspective(75.0, 4.0/3.0, 0.1, 100);

	//prog->bind();

	timer->Start(20);
}

void GLView::OnTimer(wxTimerEvent& event)
{
	//alpha += event.GetInterval() / 30.0;
	Refresh(false);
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
