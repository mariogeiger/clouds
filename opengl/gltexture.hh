#ifndef __TEXTURE_HH__
#define __TEXTURE_HH__

#include "gl.hh"

class GLTexture
{
public:
	enum Options {
		Nothing         = 0x00,
		InvertedY       = 0x01, // la première ligne de l'image devient le bas de la texture (t = 0 en haut sinon)
		Mipmap          = 0x02, // textures 2D seulement
		LinearFiltering = 0x04,
		Default         = InvertedY | Mipmap | LinearFiltering,
	};

	// décode une image PNG ou JPEG en mémoire et la charge dans la texture liée à target
	// (GL_TEXTURE_2D ou une face GL_TEXTURE_CUBE_MAP_*) ; retourne false si l'image est illisible
	static bool loadTexture(const unsigned char *data, unsigned int size, GLenum target = GL_TEXTURE_2D, int option = Default);
};

#endif
