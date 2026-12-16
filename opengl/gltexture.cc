#include "gltexture.hh"
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_ONLY_JPEG
#include "stb_image.h"

using namespace std;

bool GLTexture::loadTexture(const unsigned char *data, unsigned int size, GLenum target, int option)
{
	int width, height, channels;
	if (!stbi_info_from_memory(data, size, &width, &height, &channels)) {
		cerr << "loadTexture: " << stbi_failure_reason() << endl;
		return false;
	}
	// les niveaux de gris deviennent RGB, comme avec wxImage ; la transparence est gardée
	const bool alpha = channels == 2 || channels == 4;
	stbi_set_flip_vertically_on_load(option & InvertedY);
	unsigned char *pixels = stbi_load_from_memory(data, size, &width, &height, &channels, alpha ? 4 : 3);
	if (!pixels) {
		cerr << "loadTexture: " << stbi_failure_reason() << endl;
		return false;
	}

	// les lignes RGB ne sont pas alignées sur 4 octets
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glTexImage2D(target, 0, alpha ? GL_RGBA8 : GL_RGB8, width, height, 0, alpha ? GL_RGBA : GL_RGB, GL_UNSIGNED_BYTE, pixels);
	stbi_image_free(pixels);

	/* -----------------------------------------------------------------
	 * Paramètres pour la texture
	 * -------------------------------------------------------------- */
	const bool cubeFace = target >= GL_TEXTURE_CUBE_MAP_POSITIVE_X && target <= GL_TEXTURE_CUBE_MAP_NEGATIVE_Z;
	const GLenum texParameterTarget = cubeFace ? GL_TEXTURE_CUBE_MAP : target;
	if ((option & Mipmap) && !cubeFace) {
		glGenerateMipmap(target);
		glTexParameteri(texParameterTarget, GL_TEXTURE_MIN_FILTER, (option & LinearFiltering) ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_LINEAR);
	} else {
		glTexParameteri(texParameterTarget, GL_TEXTURE_MIN_FILTER, (option & LinearFiltering) ? GL_LINEAR : GL_NEAREST);
	}
	glTexParameteri(texParameterTarget, GL_TEXTURE_MAG_FILTER, (option & LinearFiltering) ? GL_LINEAR : GL_NEAREST);
	return true;
}
