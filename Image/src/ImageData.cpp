#include "ImageData.hpp"
#include <cstring>
#include <GL/glut.h>

ImageData::ImageData(bool hasCompletedWithNoErrors)
	:m_hasCompletedWithNoErrors(hasCompletedWithNoErrors)
{

}

ImageData::ImageData(int width, int height, bool hasAlpha, void *textureImage, int sizeOfImage)
	:m_width(width)
	,m_height(height)
	,m_hasAlpha(hasAlpha)
	,m_textureImage(textureImage)
	,m_sizeOfImage(sizeOfImage)
{
	glGenTextures(1, &m_textureID);

	PrepareTexture();
}

ImageData::ImageData(const ImageData& cpy)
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


ImageData::~ImageData()
{
	if(m_textureImage!=0)
		free(m_textureImage);

	//glDeleteTextures(1, &m_textureID);
}

void ImageData::PrepareTexture()
{
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	
	glBindTexture(GL_TEXTURE_2D, m_textureID);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, m_width,
             m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE,
             m_textureImage);

	free(m_textureImage);
	m_textureImage = 0;
}

void ImageData::SendTextureToGPU(int width, int height, void *textureImage)
{
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	
	glBindTexture(GL_TEXTURE_2D, m_textureID);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width,
             height, 0, GL_RGBA, GL_UNSIGNED_BYTE,
             textureImage);
}

uint ImageData::GetTextureID()
{
	return m_textureID;
}