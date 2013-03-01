#ifndef __CLOUD__
#define __CLOUD__

#include "shader.hh"

class Cloud
{
public:
	Cloud(int layerCount = 10, float maxVision = 100.0);
	~Cloud();
	void loadTexture(int sizex, int sizey, int sizez, double lambda, void *data); // ARGB 32bit
	void draw();
private:
	GLuint _textureId;
	Shader *_program;
	
	int _layerCount;
	float _maxVision;
};

#endif
