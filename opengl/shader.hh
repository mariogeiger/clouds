#ifndef __SHADER__
#define __SHADER__
#include <GL/glew.h>

#define GLSL(version, shader)  "#version " #version "\n" #shader

class Shader
{
public:
	Shader();
	Shader(const Shader &) = delete;
	~Shader();
	
	void init();
	
	bool addVertexSourceCode(const GLchar *src);
	bool addFragmentSourceCode(const GLchar *src);
	bool link();

	void bind();
	void release();
	
	GLint uniformLocation(const GLchar *name) const;
	
	void setUniformValue(const GLchar *name, GLfloat value);
	void setUniformValue(GLint location, GLfloat value);
	void setUniformValue(const GLchar *name, GLint value);
	void setUniformValue(GLint location, GLint value);
	
private:
	GLuint _vertex;
	GLuint _fragment;
	GLuint _program;
	bool _init;
};

#endif
