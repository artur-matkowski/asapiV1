#ifndef H_Texture
#define H_Texture
#include "../Image/inc/ImageBuilder.hpp"
#include "ComponentBase.hpp"
#include <map>

#include "OpenGL.hpp"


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

	void UseTexture()
	{
		GetTexture().BindTexture();
	}

};

#endif
