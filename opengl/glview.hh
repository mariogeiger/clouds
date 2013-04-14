#ifndef __GLVIEW__
#define __GLVIEW__

#include <GL/glew.h>
#include <GL/glu.h>
#include <GL/gl.h>
#include <wx/wx.h>
#include <wx/glcanvas.h>

#include "shader.hh"
#include "cloud.hh"
#include "skybox.hh"
#include "matrix4.hh"
#include "mountrange.hh"
#include "mountsimple.hh"

class GLView : public wxGLCanvas
{
public:
	GLView(wxFrame* parent, int* args);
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
	wxGLContext *_context;
	Shader *_prog;
	GLuint _tex1, _tex2;
	Cloud *_cloud;
	Skybox* _skybox;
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
	
	MountRange _mount;

DECLARE_EVENT_TABLE()
};

#endif
