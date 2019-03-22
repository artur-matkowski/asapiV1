#include "Image.hpp"
#include <cstring>
#include <GL/glut.h>

uint Image::m_previouslyBindedTextureID = 0;

Image::Image(bool hasCompletedWithNoErrors)
	:m_hasCompletedWithNoErrors(hasCompletedWithNoErrors)
{

}

Image::Image(int width, int height, bool hasAlpha, void *textureImage, int sizeOfImage)
	:m_width(width)
	,m_height(height)
	,m_hasAlpha(hasAlpha)
	,m_textureImage(textureImage)
	,m_sizeOfImage(sizeOfImage)
{
	glGenTextures(1, &m_textureID);
}

Image::Image(const Image& cpy)
	:m_width(cpy.m_width)
	,m_height(cpy.m_height)
	,m_hasAlpha(cpy.m_hasAlpha)
	,m_sizeOfImage(cpy.m_sizeOfImage)
	,m_hasCompletedWithNoErrors(cpy.m_hasCompletedWithNoErrors)
{
	if(cpy.m_textureImage!=0)
	{
		m_textureImage = (unsigned char*) malloc(cpy.m_sizeOfImage);
		memcpy(m_textureImage, cpy.m_textureImage, cpy.m_sizeOfImage);
	}
}


Image::~Image()
{
	if(m_textureImage!=0)
		free(m_textureImage);
}

void Image::PrepareTexture()
	{
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	
	BindTexture();

	glTexImage2D(GL_TEXTURE_2D, 0, 4, m_width,
             m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE,
             m_textureImage);

	free(m_textureImage);
	m_textureImage = 0;
}

void Image::BindTexture()
{
	if(m_previouslyBindedTextureID != m_textureID)
	{
		glBindTexture(GL_TEXTURE_2D, m_textureID);
		m_previouslyBindedTextureID = m_textureID;
	}
}

uint Image::GetTextureID()
{
	return m_textureID;
}