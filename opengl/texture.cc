#include "texture.hh"
#include <wx/image.h>
#include <string>

using namespace std;

bool Texture::handlersInitialized = false;

void Texture::loadTexture(const wxString &path, GLenum target, GLint filter, GLint wrap)
{
	if (!handlersInitialized) {
		wxInitAllImageHandlers();
		handlersInitialized = true;
	}
	
	if(!wxFileExists(path))
		throw string("loadTexture : file not found");
	
	wxImage image(path, wxBITMAP_TYPE_ANY);
	loadTexture(image, target, filter, wrap);
}

void Texture::loadTexture(wxInputStream &inputStream, GLenum target, GLint filter, GLint wrap)
{
	if (!handlersInitialized) {
		wxInitAllImageHandlers();
		handlersInitialized = true;
	}

	wxImage image(inputStream, wxBITMAP_TYPE_ANY);
	loadTexture(image, target, filter, wrap);
}

void Texture::loadTexture(const wxImage &image, GLenum target, GLint filter, GLint wrap)
{
	int width = image.GetWidth();
	int height = image.GetHeight();
	
	// glPixelStorei sets pixel storage modes that affect glTexImage2D
	// 1 (byte-alignment)
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	if (!image.HasAlpha()) {
		glTexImage2D(target, 0, 3, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, image.GetData());
	} else {
		unsigned char *src = image.GetData();
		GLubyte data[height][width][4];
		for (int y = 0; y < height; ++y) {
			for (int x = 0; x < width; ++x) {
				//memcpy(&data[y][x][0], src, 3);
				data[y][x][0] = image.GetRed(x, y);
				data[y][x][1] = image.GetGreen(x, y);
				data[y][x][2] = image.GetBlue(x, y);
				data[y][x][3] = image.GetAlpha(x, y);
			}
		}
		glTexImage2D(target, 0, 4, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
	}

	glTexParameteri(target, GL_TEXTURE_MIN_FILTER, filter);
	glTexParameteri(target, GL_TEXTURE_MAG_FILTER, filter);
	glTexParameteri(target, GL_TEXTURE_WRAP_S, wrap);
	glTexParameteri(target, GL_TEXTURE_WRAP_T, wrap);	
	glTexParameteri(target, GL_TEXTURE_WRAP_R, wrap);	
}
