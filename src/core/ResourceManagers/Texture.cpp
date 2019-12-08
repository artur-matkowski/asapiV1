#include "Texture.hpp"
#include "Log.hpp"

uint Texture::m_previouslyBindedTextureID = 0;

Texture::Texture(std::string filename)
{
	ImageDataConstructor* imgConstructor = new pngConstructor(filename);
    ImageData * texture = new ImageData(ImageDataBuilder::BuildImageData(imgConstructor));

	glGenTextures(1, &m_textureID);
	//texture->PrepareTexture();

    SendTextureToGPU(texture->GetWidth(), texture->GetHeight(), texture->GetData());

    Debug::Trace << "Loading texture for first time "<< filename <<" textureId:"<< m_textureID <<", W:"<< m_width <<", H:" << m_height << std::endl;

    delete imgConstructor;
    delete texture;
}



Texture::~Texture()
{
	{
		glDeleteTextures(1, &m_textureID);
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
	}
}

void Texture::SendTextureToGPU(int width, int height, void *textureImage)
{
    m_width = width;
    m_height = height;

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	
	glBindTexture(GL_TEXTURE_2D, m_textureID);
	m_previouslyBindedTextureID = m_textureID;

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width,
             height, 0, GL_RGBA, GL_UNSIGNED_BYTE,
             textureImage);
}

void Texture::SetSamplerMode(GLint min, GLint mag)
{
	minSamplerMode = min;
	magSamplerMode = mag;
}