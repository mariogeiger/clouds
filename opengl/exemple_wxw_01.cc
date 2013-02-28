// On inclut les bibliothèques nécessaires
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
// sous-fenêtre de dessin OpenGL pour une sphère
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

private:
  GLUquadric* sphere;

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
  Vue_OpenGL* fogl;
};

/* ===================================================================
   Implementation de Vue_OpenGL
   =================================================================== */

BEGIN_EVENT_TABLE(Vue_OpenGL, wxGLCanvas)
    EVT_PAINT(Vue_OpenGL::dessine)
END_EVENT_TABLE()

// ======================================================================
Vue_OpenGL::Vue_OpenGL( wxWindow*      parent
                      , wxSize  const& taille
                      , wxPoint const& position
                      )
: wxGLCanvas(parent, wxID_ANY, position, taille, 
             wxSUNKEN_BORDER|wxFULL_REPAINT_ON_RESIZE , wxT("") )
,  sphere(gluNewQuadric())
{}

// ======================================================================
void Vue_OpenGL::dessine(wxPaintEvent&)
{
  if (!GetContext()) return;

  // indique que le code openGL qui suit est pour ce composant GL_Window
  SetCurrent();
      
  // commence par effacer l'ancienne image
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  /* part du système de coordonnées de base 
   * (dessin à l'origine : matrice identité) */
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  // fixe le point de vue 
  gluLookAt(1.0, 1.0, 5.0,  // position (x, y, z) de l'oeil
            0.0, 0.0, 0.0,  // point visé  (x', y', z')
            0.0, 0.0, 1.0); /* vecteur representant la direction verticale
                               de la vue (non parallèle à la direction de 
                               visée)                                      */

  /* défini la couleur (rouge, vert, bleu) et la transparence de tout
   * ce qui suit.
   * Ici : bleu pur pas du tout transparent                           */ 
  glColor4d(0.0, 0.0, 1.0, 1.0);

  // mode de dessin : ici, fil de fer
  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

  // dessine une sphère de rayon 1 découpée en 30x30 "morceaux"
  gluSphere(sphere, 1.0, 30, 30);

  // Finalement, on envoie le dessin à l'écran
  glFlush();
  SwapBuffers();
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

// ======================================================================
Fenetre::Fenetre( wxString const& titre 
                , wxSize   const& taille
                , wxPoint  const& position
                , long            style
                )
: wxFrame(0, wxID_ANY, titre, position, taille, style)
, fogl(new Vue_OpenGL(this))
{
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
  Fenetre* f = new Fenetre(wxT("Premier exemple"), // avec un titre
                           wxSize(800, 600));      // et de taille 800x600
  SetTopWindow(f);
  return (f != 0);
}

/* ===================================================================
   Equivalent de main()
   =================================================================== */
IMPLEMENT_APP(GUI)
