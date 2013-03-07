#ifndef __CLOUD__
#define __CLOUD__

#include "shader.hh"

class Cloud
{
public:
	Cloud();
	~Cloud();
	void setLambda(float lambda);
	void setLayerCount(int layerCount);
	void setVision(float near, float fare);
	void init();
	void loadTexture(int sizex, int sizey, int sizez, void *data); // ARGB 32bit
	void draw();
private:
	GLuint _textureId;
	Shader *_program;
	
	int _layerCount;
	float _near, _fare;
	
	int _sizex, _sizey, _sizez;
	float _lambda;
};

#endif
