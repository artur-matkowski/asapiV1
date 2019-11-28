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
}
