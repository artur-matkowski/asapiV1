#ifndef H_Texture
#define H_Texture
#include "../Image/inc/ImageBuilder.hpp"
#include "ComponentBase.hpp"
#include <map>

//Include OpenGL header files, so that we can use OpenGL
#ifdef __APPLE__
#include <OpenGL/OpenGL.h>
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif


class Texture: public ComponentBase
{
	Image* texture = 0;
	std::string path;
	static std::map<std::string, Image*> filename2LoadedTextureMap;
	static std::map<std::string, int> filename2LoadedTextureCopiesCounter;

	GLint magSamplerMode = GL_NEAREST;
	GLint minSamplerMode = GL_NEAREST;


public:
	Texture(std::string filename);
	~Texture();

	Image& GetTexture()
	{

		return *texture;
	}

	ComponentType ComponentTypeID()
	{
		return TEXTURE;
	}

	GLint GetMagSamplerMode()
	{
		return magSamplerMode;
	}
	GLint GetMinSamplerMode()
	{
		return minSamplerMode;
	}

};

#endif
