#ifndef __GLVIEW__
#define __GLVIEW__

#include <GL/glew.h>
#include <GL/glu.h>
#include <GL/gl.h>
#include <wx/wx.h>
#include <wx/glcanvas.h>

#include "glshader.hh"
#include "glcloud.hh"
#include "glskybox.hh"
#include "glmount.hh"
#include "matrix4.hh"
#include "system.hh"

class GLView : public wxGLCanvas
{
public:
	GLView(System* system, wxFrame* parent, int* args);
	~GLView();

	void initGL();
	void resized(wxSizeEvent& evt);
	void render(wxPaintEvent& evt);

	void timerElapsed(wxTimerEvent& event);
	void mouseMoved(wxMouseEvent& event);
	void keyPressed(wxKeyEvent& event);
	void keyReleased(wxKeyEvent& event);

	void setLayerCount(long layerCount);
private:
	void loadSky();

	System* _system;

	wxGLContext *_context;
	GLCloud *_cloud;
	GLSkybox* _skybox;
	GLMount* _mount;
	wxTimer* _timer;
	static int TIMER_ID;
	
	// view control
	Vec3f _origin;
	Vec3f _right, _forward, _up;
	enum class Key : uint { W= (1u << 0)
	                      , S= (1u << 1)
	                      , A= (1u << 2)
	                      , D= (1u << 3)
	                      , Q= (1u << 4)
	                      , E= (1u << 5)
	                      , R= (1u << 6)
	                      , F= (1u << 7) };
	uint _pressed;
	long _mouseLastX, _mouseLastY;
	
DECLARE_EVENT_TABLE()
};

#endif
