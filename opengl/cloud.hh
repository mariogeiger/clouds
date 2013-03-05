#ifndef __CLOUD__
#define __CLOUD__

#include "shader.hh"

class Cloud
{
public:
	Cloud(int layerCount = 10, float maxVision = 100.0);
	~Cloud();
	void setLambda(float lambda);
	void loadTexture(int sizex, int sizey, int sizez, void *data); // ARGB 32bit
	void draw();
private:
	GLuint _textureId;
	int _textureNumber;
	Shader *_program;
	
	int _layerCount;
	float _maxVision;
	
	int _sizex, _sizey, _sizez;
	float _lambda;
};

#endif
