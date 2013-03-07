#ifndef __TEXTURE_HH__
#define __TEXTURE_HH__

#include <GL/gl.h>
#include <wx/wx.h>

class Texture
{
public:
	static void loadTexture(const wxString &path, GLenum target = GL_TEXTURE_2D, GLint filter = GL_NEAREST, GLint wrap = GL_CLAMP_TO_EDGE);
	static void loadTexture(wxInputStream &inputStream, GLenum target = GL_TEXTURE_2D, GLint filter = GL_NEAREST, GLint wrap = GL_CLAMP_TO_EDGE);
	static void loadTexture(const wxImage &image, GLenum target = GL_TEXTURE_2D, GLint filter = GL_NEAREST, GLint wrap = GL_CLAMP_TO_EDGE);
private:
	static bool handlersInitialized;
};

#endif
