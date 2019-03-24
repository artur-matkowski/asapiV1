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

	void BindTexture()
	{
		//texture->BindTexture();

		if(m_previouslyBindedTextureID != m_textureID)
		{
			glBindTexture(GL_TEXTURE_2D, m_textureID);
			m_previouslyBindedTextureID = m_textureID;
		}


		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minSamplerMode);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magSamplerMode);

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	}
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
