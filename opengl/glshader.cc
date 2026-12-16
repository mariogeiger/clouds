#include "glshader.hh"
#include <iostream>
#include <vector>
using namespace std;

namespace {
const GLchar *header =
	"#version 300 es\n"
	"precision highp float;\n"
	"precision highp sampler3D;\n";

// compile un étage ; retourne 0 et affiche le journal en cas d'erreur
GLuint compile(GLenum type, const GLchar *source)
{
	GLuint shader = glCreateShader(type);
	const GLchar *sources[] = { header, source };
	glShaderSource(shader, 2, sources, nullptr);
	glCompileShader(shader);

	GLint compiled = GL_FALSE;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
	if (compiled == GL_TRUE)
		return shader;

	GLint length = 0;
	glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
	vector<GLchar> log(length > 1 ? length : 1, '\0');
	glGetShaderInfoLog(shader, log.size(), nullptr, log.data());
	cerr << (type == GL_VERTEX_SHADER ? "vertex" : "fragment") << " shader compilation failed:\n" << log.data() << endl;
	glDeleteShader(shader);
	return 0;
}
}

GLShader::GLShader()
	: _program(0)
{
}

GLShader::~GLShader()
{
	free();
}

bool GLShader::build(const GLchar *vertexSource, const GLchar *fragmentSource)
{
	free();
	GLuint vertex = compile(GL_VERTEX_SHADER, vertexSource);
	GLuint fragment = compile(GL_FRAGMENT_SHADER, fragmentSource);
	if (vertex == 0 || fragment == 0) {
		glDeleteShader(vertex);
		glDeleteShader(fragment);
		return false;
	}

	_program = glCreateProgram();
	glAttachShader(_program, vertex);
	glAttachShader(_program, fragment);
	glLinkProgram(_program);
	// le programme garde les étages liés ; ils seront détruits avec lui
	glDeleteShader(vertex);
	glDeleteShader(fragment);

	GLint linked = GL_FALSE;
	glGetProgramiv(_program, GL_LINK_STATUS, &linked);
	if (linked == GL_TRUE)
		return true;

	GLint length = 0;
	glGetProgramiv(_program, GL_INFO_LOG_LENGTH, &length);
	vector<GLchar> log(length > 1 ? length : 1, '\0');
	glGetProgramInfoLog(_program, log.size(), nullptr, log.data());
	cerr << "program link failed:\n" << log.data() << endl;
	free();
	return false;
}

void GLShader::free()
{
	if (_program != 0) {
		glDeleteProgram(_program);
		_program = 0;
	}
}

void GLShader::bind()
{
	glUseProgram(_program);
}

void GLShader::release()
{
	glUseProgram(0);
}

GLint GLShader::uniformLocation(const GLchar *name) const
{
	return glGetUniformLocation(_program, name);
}

void GLShader::setUniformValue(const GLchar *name, GLfloat value)
{
	setUniformValue(uniformLocation(name), value);
}

void GLShader::setUniformValue(GLint location, GLfloat value)
{
	glUniform1f(location, value);
}

void GLShader::setUniformValue(const GLchar *name, GLint value)
{
	setUniformValue(uniformLocation(name), value);
}

void GLShader::setUniformValue(GLint location, GLint value)
{
	glUniform1i(location, value);
}

void GLShader::setUniformValue(const GLchar *name, GLfloat value0, GLfloat value1, GLfloat value2)
{
	setUniformValue(uniformLocation(name), value0, value1, value2);
}

void GLShader::setUniformValue(GLint location, GLfloat value0, GLfloat value1, GLfloat value2)
{
	glUniform3f(location, value0, value1, value2);
}

void GLShader::setUniformValue(const GLchar *name, const Matrix4 &value)
{
	setUniformValue(uniformLocation(name), value);
}

void GLShader::setUniformValue(GLint location, const Matrix4 &value)
{
	glUniformMatrix4fv(location, 1, GL_FALSE, value.data());
}
