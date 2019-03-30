#ifndef H_Texture
#define H_Texture
#include "../Image/inc/ImageBuilder.hpp"
#include "ComponentBase.hpp"
#include <map>

#include "OpenGL.hpp"


class Texture: public ComponentBase
{
	std::string path;
	static std::map<std::string, Texture*> filename2LoadedTextureMap;
	static std::map<std::string, int> filename2LoadedTextureCopiesCounter;

	GLint magSamplerMode = GL_NEAREST;
	GLint minSamplerMode = GL_NEAREST;


	uint m_textureID;
	int m_width, m_height;

	static uint m_previouslyBindedTextureID;


public:
	Texture(std::string filename);
	~Texture();

	ComponentType ComponentTypeID()
	{
		return TEXTURE;
	}

	void BindTexture();
	
	int GetWidth()
	{
		return m_width;
	}
	int GetHeight()
	{
		return m_height;
	}
	uint GetTextureID()
	{
		return m_textureID;
	}


};

#endif
