#ifndef H_Texture
#define H_Texture
#include "../Image/inc/ImageBuilder.hpp"
#include "ComponentBase.hpp"
#include <map>

#include "OpenGL.hpp"


class Texture: public ComponentBase
{
	std::string path;
	static std::map<std::string, uint> filename2LoadedTextureMap;
	static std::map<std::string, int> filename2LoadedTextureCopiesCounter;

	GLint magSamplerMode = GL_NEAREST;
	GLint minSamplerMode = GL_NEAREST;


	uint m_textureID;
	static uint m_previouslyBindedTextureID;
	uint m_width;
	uint m_height;


public:
	Texture(std::string filename);
	~Texture();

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

	void BindTexture()
	{
		if(m_previouslyBindedTextureID != m_textureID)
		{
			glBindTexture(GL_TEXTURE_2D, m_textureID);
			m_previouslyBindedTextureID = m_textureID;

		
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minSamplerMode);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magSamplerMode);

			glEnable(GL_BLEND);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		}
	}

	uint GetTextureID()
	{
		return m_textureID;
	}

	int GetWidth()
	{
		return m_width;
	}
	int GetHeight()
	{
		return m_height;
	}

};

#endif
