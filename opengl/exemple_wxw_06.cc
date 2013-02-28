#include "wx/wxprec.h"
#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif
#include "wx/glcanvas.h" // Pour combiner wxWidgets et OpenGL
#include <cmath> // pour la fonction sin()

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

  virtual ~Vue_OpenGL() {}

  void InitOpenGL();

protected:
  void dessine(wxPaintEvent& evenement);
  void OnSize(wxSizeEvent& evenement);
  void OnEnterWindow(wxMouseEvent& evenement) { SetFocus(); }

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

BEGIN_EVENT_TABLE(Vue_OpenGL, wxGLCanvas)
    EVT_PAINT(        Vue_OpenGL::dessine       )
    EVT_SIZE(         Vue_OpenGL::OnSize        )
    EVT_ENTER_WINDOW( Vue_OpenGL::OnEnterWindow )
END_EVENT_TABLE()

// ======================================================================
Vue_OpenGL::Vue_OpenGL( wxWindow*      parent
                      , wxSize  const& taille
                      , wxPoint const& position
                      )
: wxGLCanvas(parent, wxID_ANY, position, taille, 
             wxSUNKEN_BORDER|wxFULL_REPAINT_ON_RESIZE , wxT("") )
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
  gluLookAt(0.0, 0.0, 7.5,
            0.0, 0.0, 0.0,
            0.0, 1.0, 0.0);

  const double xmax(6.0);
  const double xmin(-xmax);
  const double ymax(4.5);
  const double ymin(-ymax);

  /* dessin du cadre (pourrait être fait autrement, mais ici pour
     illustrer la primitive LINE_STRIP)
  */
  glColor4d(1.0, 1.0, 1.0, 1.0);
  glBegin(GL_LINE_STRIP); 
    glVertex3d(xmax, ymin, 0.0);
    glVertex3d(xmax, ymax, 0.0);
    glVertex3d(xmin, ymax, 0.0);
    glVertex3d(xmin, ymin, 0.0);
    glVertex3d(xmax, ymin, 0.0);
  glEnd();

  // dessin (en bleu) de l'axe des abscisses
  glColor4d(0.0, 0.0, 1.0, 1.0);
  glBegin(GL_LINE_STRIP); 
    glVertex3d(xmin,  0.0, 0.0);
    glVertex3d(xmax,  0.0, 0.0);
  glEnd();

  // dessin de l'axe des ordonnées
  glBegin(GL_LINE_STRIP); 
    glVertex3d( 0.0, ymin, 0.0);
    glVertex3d( 0.0, ymax, 0.0);
  glEnd();

  // dessin (en vert et en guise d'exemple) de la fonction sinus 
  glColor4d(0.0, 1.0, 0.0, 1.0);
  const double pas(0.1);
  glBegin(GL_LINE_STRIP); 
  for (double x(xmin); x <= xmax; x += pas) {
    glVertex3d( x, 0.8*ymax*sin(x), 0.0);
  }
  glEnd();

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
  } 
}

// ======================================================================
void Vue_OpenGL::InitOpenGL() 
{
  // Initialisation OpenGL

  SetCurrent();

  // active la gestion de la profondeur
  glEnable(GL_DEPTH_TEST);
  

  // fixe la perspective
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluPerspective(65.0, 4./3., 1.0, 1000.0);

  // fixe la couleur du fond à noir
  glClearColor(0.0, 0.0, 0.0, 1.0);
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
bool GUI::OnInit()
{
  // Crée la fenêtre principale
  Fenetre* f = new Fenetre(wxT("Fonction sinus"),
                           wxSize(800, 600));
  SetTopWindow(f);
  return (f != 0);
}

/* ===================================================================
   Equivalent de main()
   =================================================================== */
IMPLEMENT_APP(GUI)
