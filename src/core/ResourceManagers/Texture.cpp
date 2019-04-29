#include "Texture.hpp"
#include "LOG.hpp"

uint Texture::m_previouslyBindedTextureID = 0;

Texture::Texture(std::string filename)
{
	ImageConstructor* imgConstructor = new pngConstructor(filename);
    Image * texture = new Image(ImageBuilder::BuildImage(imgConstructor));
	texture->PrepareTexture();
    delete imgConstructor;

    m_previouslyBindedTextureID = 0;
    m_textureID = texture->GetTextureID();
    m_width = texture->GetWidth();
    m_height = texture->GetHeight();

    LOG_DEBUG("Loading texture for first time %s textureId:%d, W:%d, H:%d", filename.c_str(), m_textureID, m_width, m_height);

    delete texture;
}



Texture::~Texture()
{
	{
		//TODO delete texture from openGL
	}
}


void Texture::BindTexture()
{
	//TODO texture binding
	//LOG_DEBUG("prev tex ID:%d, current tex ID:%d", m_previouslyBindedTextureID, m_textureID);
	//if(m_previouslyBindedTextureID != m_textureID)
	{
		glBindTexture(GL_TEXTURE_2D, m_textureID);
		m_previouslyBindedTextureID = m_textureID;

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minSamplerMode);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magSamplerMode);

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	}
}


void Texture::SetSamplerMode(GLint min, GLint mag)
{
	minSamplerMode = min;
	magSamplerMode = mag;
}