#ifndef __GLCLOUD_HH__
#define __GLCLOUD_HH__

#include "glshader.hh"
#include "array3d.hh"

class GLCloud
{
public:
	GLCloud();
	GLCloud(const GLCloud &) = delete;
	~GLCloud();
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
	GLShader *_program;
	
	int _layerCount;
	float _near, _fare;
	
	float _lambda;
	
	Array3D<GLuint> _data;
	bool _updated;
};

#endif
