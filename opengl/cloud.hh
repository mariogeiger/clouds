#ifndef __CLOUD__
#define __CLOUD__

#include "shader.hh"
#include "array3d.hh"

class Cloud
{
public:
	Cloud();
	Cloud(const Cloud &) = delete;
	~Cloud();
	void setLambda(float lambda);
	void setLayerCount(int layerCount);
	void setVision(float near, float fare);
	void setSize(int sizex, int sizey, int sizez);
	void setVoxel(int x, int y, int z, GLuint voxel);
	
	void init();
	void draw();
private:
	void uploadTexture();

	GLuint _textureId;
	Shader *_program;
	
	int _layerCount;
	float _near, _fare;
	
	float _lambda;
	
	Array3D<GLuint> _data;
	bool _updated;
};

#endif
