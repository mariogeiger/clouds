#include <wx/mstream.h>
#include "skybox.hh"
#include "texture.hh"

// ------------------------- GLSL shaders ------------------------------
static const GLchar *vsrc = GLSL(120,
varying vec4 p;
void main(void)
{
	p = gl_Position = gl_ProjectionMatrix * mat4(mat3(gl_ModelViewMatrix)) * gl_Vertex;
	gl_TexCoord[0] = gl_MultiTexCoord0;
}
);

static const GLchar *fsrc = GLSL(120,
varying vec4 p;
uniform samplerCube tex0;
void main (void)
{
	gl_FragColor = textureCube(tex0, gl_TexCoord[0].xyz);// + gl_TexCoord[0];
}
); 

Skybox::Skybox()
{
}

Skybox::~Skybox() 
{
	glDeleteTextures(6, textures);
}

void Skybox::loadTexture(int faceId, unsigned int size, const unsigned char *data) 
{
	wxMemoryInputStream input(data, size);
	glBindTexture(GL_TEXTURE_CUBE_MAP_POSITIVE_X + faceId, textures[faceId]);
	Texture::loadTexture(input, GL_TEXTURE_CUBE_MAP_POSITIVE_X + faceId, Texture::InvertedY | Texture::LinearFiltering | Texture::Mipmap);
	//glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	//glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	//glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
}

void Skybox::init()
{
	glGenTextures(6, textures);
	_program.init();
	_program.addVertexSourceCode(vsrc);
	_program.addFragmentSourceCode(fsrc);
	_program.link();
	_program.bind();
	_program.setUniformValue("tex0", 0);
	_program.release();
}

void Skybox::draw()
{
	glEnable(GL_TEXTURE_CUBE_MAP);
	glActiveTexture(GL_TEXTURE0);
	
	static const GLfloat vertices[72] = {
        // -Z
        -1.0, +1.0, -1.0,
        -1.0, -1.0, -1.0,
        +1.0, -1.0, -1.0,
        +1.0, +1.0, -1.0,

        // -X
        -1.0, +1.0, +1.0,
        -1.0, -1.0, +1.0,
        -1.0, -1.0, -1.0,
        -1.0, +1.0, -1.0,

        // +Z
        +1.0, +1.0, +1.0,
        +1.0, -1.0, +1.0,
        -1.0, -1.0, +1.0,
        -1.0, +1.0, +1.0,

        // +X
        +1.0, +1.0, -1.0,
        +1.0, -1.0, -1.0,
        +1.0, -1.0, +1.0,
        +1.0, +1.0, +1.0,

        // -Y
        -1.0, -1.0, -1.0,
        -1.0, -1.0, +1.0,
        +1.0, -1.0, +1.0,
        +1.0, -1.0, -1.0,

        // +Y
        +1.0, +1.0, -1.0,
        +1.0, +1.0, +1.0,
        -1.0, +1.0, +1.0,
        -1.0, +1.0, -1.0
    };
    
    _program.bind();
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, vertices);
    glClientActiveTexture(GL_TEXTURE0);
    glTexCoordPointer(3, GL_FLOAT, 0, vertices);
    
	glDepthMask(GL_FALSE);
	glDrawArrays(GL_QUADS, 0, 24);
	glDepthMask(GL_TRUE);
    
    glDisableClientState(GL_VERTEX_ARRAY);
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    _program.release();
}
