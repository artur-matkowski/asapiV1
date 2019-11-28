#ifndef H_Texture
#define H_Texture
#include "../Image/inc/ImageDataBuilder.hpp"
#include "ComponentBase.hpp"
#include <map>

#include "OpenGL.hpp"


class Texture: public Component<Texture>
{
	std::string path;

	GLint magSamplerMode = GL_NEAREST;
	GLint minSamplerMode = GL_NEAREST;


	uint m_textureID;
	int m_width, m_height;

	static uint m_previouslyBindedTextureID;


	Texture(std::string filename);
	friend class ResourceManagerSystem;
public:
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

	void SetSamplerMode(GLint min, GLint mag);

	void SendTextureToGPU(int width, int height, void *textureImage);

};

#endif
