#include <GL/glew.h>
#include "wx/wxprec.h"
#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif
#include "wx/glcanvas.h" // Pour combiner wxWidgets et OpenGL

// ----------------------------------------------------------------------
// Nouvelle application
class GUI : public wxApp
{
public:
  bool OnInit();
};

// ----------------------------------------------------------------------
// sous-fenetre de dessin OpenGL
class Vue_OpenGL : public wxGLCanvas
{
public:
  Vue_OpenGL( wxWindow*      parent
            , wxSize  const& taille   = wxDefaultSize     
            , wxPoint const& position = wxDefaultPosition
            );

  virtual ~Vue_OpenGL() { gluDeleteQuadric(sphere); }

  void InitOpenGL();

protected:
  void dessine(wxPaintEvent& evenement);
  void OnSize(wxSizeEvent& evenement);
  void OnKeyDown(wxKeyEvent& evenement);
  void OnEnterWindow(wxMouseEvent& evenement) { SetFocus(); }
  void OnTimer(wxTimerEvent& event);

  void RotateTheta(GLdouble deg);
  void RotatePhi(GLdouble deg);
  void deplace(double dr);
  
private:
  GLUquadric* sphere;
  double theta;
  double phi;
  double alpha;
  double r;
  GLuint vertexShaderObject, fragmentShaderObject;
  GLuint ProgramObject;

  // le "Timer"
  wxTimer* timer;
  static int TIMER_ID;

  // le paramètre dépendant du temps
  double position;

DECLARE_EVENT_TABLE()
};

// ----------------------------------------------------------------------
// fenetre(s) principale(s)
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

  Vue_OpenGL* fogl;

DECLARE_EVENT_TABLE()
};

/* ===================================================================
   Implementation de Vue_OpenGL
   =================================================================== */

int Vue_OpenGL::TIMER_ID(12);

BEGIN_EVENT_TABLE(Vue_OpenGL, wxGLCanvas)
    EVT_PAINT(          Vue_OpenGL::dessine       )
    EVT_SIZE(           Vue_OpenGL::OnSize        )
    EVT_KEY_DOWN(       Vue_OpenGL::OnKeyDown     )
    EVT_ENTER_WINDOW(   Vue_OpenGL::OnEnterWindow )
    EVT_TIMER(TIMER_ID, Vue_OpenGL::OnTimer       )
END_EVENT_TABLE()

// ======================================================================
Vue_OpenGL::Vue_OpenGL( wxWindow*      parent
                      , wxSize  const& taille
                      , wxPoint const& position
                      )
: wxGLCanvas(parent, wxID_ANY, position, taille, 
             wxSUNKEN_BORDER|wxFULL_REPAINT_ON_RESIZE , wxT(""))
, sphere(gluNewQuadric())
, theta(35.0), phi(20.0), r(5.0)
, timer(new wxTimer(this, TIMER_ID))
, position(0.0)
{}

// ======================================================================
void Vue_OpenGL::dessine(wxPaintEvent&)
{
  if (!GetContext()) return;

  SetCurrent();

  // commence par effacer l'ancienne image
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  /* part du système de coordonnées de base 
   * (dessin à l'origine : matrice identité) */
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  // place la caméra
  gluLookAt(r,   0.0, 0.0,
            0.0, 0.0, 0.0,
            0.0, 0.0, 1.0);
  glRotated(theta, 0.0, 1.0, 0.0); 
  glRotated(phi,   0.0, 0.0, 1.0);

  
  // dessin de la première sphère
  glPushMatrix();                // Sauvegarder l'endroit où l'on se trouve
  glColor4d(0.0, 0.0, 1.0, 1.0); // Choisir la couleur (bleu ici)
  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
  gluSphere(sphere, 1.0, 30, 30);// Dessiner une sphère
  glPopMatrix();                 // Revenir à l'ancienne position
  
  // dessin du cube
  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  glPushMatrix();
  
  glRotated(alpha, 0.0, 0.0, 1.0);
  glTranslated(2.0, 0.0, 0.0);
  glRotated(2*alpha, 0., 0., 1.);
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
  glPopMatrix();

  // Finalement, on envoie le dessin à l'écran
  glFlush();
  SwapBuffers();
}

// ======================================================================
void Vue_OpenGL::OnSize(wxSizeEvent& event)
{
  // Nécessaire pour mettre à jour le contexte sur certaines plateformes
  wxGLCanvas::OnSize(event);

  if (GetContext()) {
    // set GL viewport (not called by wxGLCanvas::OnSize on all platforms...)
    int w, h;
    GetClientSize(&w, &h);
    SetCurrent();
    glViewport(0, 0, (GLint) w, (GLint) h);
    
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(120.0, 1.0*w/h, 1, 1000);
  } 
}

// ======================================================================
void Vue_OpenGL::OnKeyDown( wxKeyEvent& event )
{
  switch( event.GetKeyCode() ) {
  case WXK_LEFT: 
    RotatePhi( 2.0);
    Refresh(false);
    break;

  case WXK_RIGHT: 
    RotatePhi( -2.0);
    Refresh(false);
    break;

  case WXK_UP: 
    RotateTheta( 2.0);
    Refresh(false);
    break;

  case WXK_DOWN: 
    RotateTheta(-2.0);
    Refresh(false);
    break;

  case WXK_HOME:
    r     =  5.0;   // On revient à un point fixé
    theta = 35.0;
    phi   = 20.0;
    Refresh(false);
    break;

  case WXK_PAGEUP:
    deplace(-1.0);    // On se rapproche
    Refresh(false);
    break;

  case WXK_PAGEDOWN:
    deplace(1.0);     // On s'éloigne
    Refresh(false);
    break;

  // Pause sur la touche "espace"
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

// ======================================================================
void Vue_OpenGL::RotateTheta(GLdouble deg)
{
  theta += deg;
  while (theta < -180.0) { theta += 360.0; }
  while (theta >  180.0) { theta -= 360.0; }
}

// ======================================================================
void Vue_OpenGL::RotatePhi(GLdouble deg)
{
  phi += deg;
  while (phi <   0.0) { phi += 360.0; }
  while (phi > 360.0) { phi -= 360.0; }
}

// ======================================================================
void Vue_OpenGL::deplace(GLdouble dr)
{
  r += dr;
  if (r < 1.0) r = 1.0;
  else if (r > 1000.0) r = 1000.0;
}

const GLchar *VertexShaderSource = 
"void main(void)"
"{"
"   gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;"
"   gl_FrontColor = gl_Color;"
"}";

const GLchar *FragmentShaderSource =
"void main (void)"
"{"
"   gl_FragColor = gl_Color * pow(sin(gl_FragCoord.x * 0.1), 2.0);"
"}"; 

// ======================================================================
void Vue_OpenGL::InitOpenGL() 
{
	glewInit();
  // Initialisation OpenGL

  SetCurrent();

  // active la gestion de la profondeur
  glEnable(GL_DEPTH_TEST);   
  //glEnable(GL_CULL_FACE); 

  // active la transparence
  glEnable (GL_BLEND);
  // Pixels can be drawn using a function that blends
   //         the incoming (source) RGBA values with the RGBA values
   //         that are already in the frame buffer (the destination values).
  glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  // fixe la perspective
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(65.0, 4./3., 1.0, 1000.0);

  // fixe la couleur du fond à noir
  glClearColor(0.0, 0.0, 0.0, 1.0);


  vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);
  fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);
  GLint vlength = strlen(VertexShaderSource);
  GLint flength = strlen(FragmentShaderSource);
  glShaderSourceARB(vertexShaderObject, 1, &VertexShaderSource, &vlength);
  glShaderSourceARB(fragmentShaderObject, 1, &FragmentShaderSource, &flength);
  glCompileShaderARB(vertexShaderObject);
  glCompileShaderARB(fragmentShaderObject);
  
  ProgramObject = glCreateProgram();
  glAttachShader(ProgramObject, vertexShaderObject);
  glAttachShader(ProgramObject, fragmentShaderObject);
  glLinkProgram(ProgramObject);
  glUseProgram(ProgramObject);
  
  // lance le Timer
  timer->Start(20);
}

// ======================================================================
void Vue_OpenGL::OnTimer(wxTimerEvent& event)
{
  // mise à jour de la position à partir du pas de temps (via une
  // vitesse, arbitraire ici)
  alpha += event.GetInterval() / 30.0;
  while (alpha > 360.0) alpha -= 360.0;

  // demande l'affichage
  Refresh(false);
}

/* ===================================================================
   Implementation de Fenetre
   =================================================================== */

BEGIN_EVENT_TABLE(Fenetre, wxFrame)
    EVT_MENU( wxID_EXIT, Fenetre::OnExit )
END_EVENT_TABLE()

// ======================================================================
Fenetre::Fenetre( wxString const& titre 
                , wxSize   const& taille
                , wxPoint  const& position
                , long            style
                )
: wxFrame(0, wxID_ANY, titre, position, taille, style)
, fogl(new Vue_OpenGL(this))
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

/* ===================================================================
   Implementation de l'application principale
   =================================================================== */

// ======================================================================
#include <iostream>
using namespace std;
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

/* ===================================================================
   Equivalent de main()
   =================================================================== */
IMPLEMENT_APP(GUI)
