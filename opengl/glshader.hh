#ifndef __GLSHADER_HH__
#define __GLSHADER_HH__

#include "gl.hh"
#include "matrix4.hh"

// wrap minimaliste des programmes GLSL ES 3.00 d'opengl
// les sources ne contiennent ni "#version" ni précision par défaut : build() les ajoute
class GLShader
{
public:
	GLShader();
	GLShader(const GLShader &) = delete;
	GLShader &operator =(const GLShader &) = delete;
	~GLShader();

	// compile les deux étages et lie le programme ; affiche le journal du compilateur en cas d'erreur
	bool build(const GLchar *vertexSource, const GLchar *fragmentSource);
	void free();

	void bind();
	void release();

	GLint uniformLocation(const GLchar *name) const;

	void setUniformValue(const GLchar *name, GLfloat value);
	void setUniformValue(GLint location, GLfloat value);
	void setUniformValue(const GLchar *name, GLint value);
	void setUniformValue(GLint location, GLint value);
	void setUniformValue(const GLchar *name, GLfloat value0, GLfloat value1, GLfloat value2);
	void setUniformValue(GLint location, GLfloat value0, GLfloat value1, GLfloat value2);
	void setUniformValue(const GLchar *name, const Matrix4 &value);
	void setUniformValue(GLint location, const Matrix4 &value);

private:
	GLuint _program;
};

#endif
