#ifndef H_ImageData
#define H_ImageData
#include <string>

class ImageData
{
	bool m_hasAlpha;
	bool m_hasCompletedWithNoErrors = true;
	int m_sizeOfImage;

	int m_width, m_height;
	void *m_textureImage = 0;

public:
	ImageData(bool isOk = false);
	ImageData(int width, int height, bool hasAlpha, void *textureImage, int sizeOfImage);
	ImageData(const ImageData& cpy);

	~ImageData();

	bool LoadedOk()
	{
		return m_hasCompletedWithNoErrors;
	}

	int GetWidth()
	{
		return m_width;
	}
	int GetHeight()
	{
		return m_height;
	}
	void* GetData()
	{
		return m_textureImage;
	}
};

#endif
