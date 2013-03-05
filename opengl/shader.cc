#include "shader.hh"
#include <iostream>
#include <cstring>
using namespace std;

Shader::Shader()
{
	vertex = glCreateShader(GL_VERTEX_SHADER);
	fragment = glCreateShader(GL_FRAGMENT_SHADER);
	program = glCreateProgram();
	glAttachShader(program, vertex);
	glAttachShader(program, fragment);
}

Shader::~Shader()
{
	glDetachShader(program, vertex);
	glDetachShader(program, fragment);
	glDeleteObjectARB(vertex);
	glDeleteObjectARB(fragment);
	glDeleteShader(program);
}

bool Shader::addVertexSourceCode(const GLchar *src)
{
	GLint len = strlen(src);
	glShaderSourceARB(vertex, 1, &src, &len);
	glCompileShaderARB(vertex);
	
	GLint compiled = 0;
	glGetShaderiv(vertex, GL_COMPILE_STATUS, &compiled);

	if (compiled == GL_TRUE)
		return true;

	GLint blen = 0;
	GLsizei slen = 0;

	glGetShaderiv(vertex, GL_INFO_LOG_LENGTH , &blen);       
	if (blen > 1)
	{
		GLchar* compiler_log = new GLchar[blen];
		glGetInfoLogARB(vertex, blen, &slen, compiler_log);
		cout << "vertex_compiler_log:\n" << compiler_log << endl;
		delete[] compiler_log;
	}
	return false;
}

bool Shader::addFragmentSourceCode(const GLchar *src)
{
	GLint len = strlen(src);
	glShaderSourceARB(fragment, 1, &src, &len);
	glCompileShaderARB(fragment);
	
	GLint compiled = 0;
	glGetShaderiv(fragment, GL_COMPILE_STATUS, &compiled);

	if (compiled == GL_TRUE)
		return true;

	GLint blen = 0;
	GLsizei slen = 0;

	glGetShaderiv(fragment, GL_INFO_LOG_LENGTH , &blen);       
	if (blen > 1)
	{
		GLchar* compiler_log = new GLchar[blen];
		glGetInfoLogARB(fragment, blen, &slen, compiler_log);
		cerr << "fragment_compiler_log:\n" << compiler_log << endl;
		delete[] compiler_log;
	}
	return false;
}

bool Shader::link()
{
	glLinkProgram(program);

	GLint linked;
	glGetProgramiv(program, GL_LINK_STATUS, &linked);
	
	if (linked == GL_FALSE)
		cerr << "program_link_error" << endl;

	return linked == GL_TRUE;
}

void Shader::bind()
{
	glUseProgram(program);
}

void Shader::release()
{
	glUseProgram(0);
}

GLint Shader::uniformLocation(const GLchar *name) const
{
	return glGetUniformLocation(program, name);
}

void Shader::setUniformValue(const GLchar *name, GLfloat value)
{
	setUniformValue(uniformLocation(name), value);
}

void Shader::setUniformValue(GLint location, GLfloat value)
{
	glUniform1fv(location, 1, &value);
}

void Shader::setUniformValue(const GLchar *name, GLint value)
{
	setUniformValue(uniformLocation(name), value);
}

void Shader::setUniformValue(GLint location, GLint value)
{
	glUniform1i(location, value);
}
