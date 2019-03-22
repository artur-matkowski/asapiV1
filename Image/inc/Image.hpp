#ifndef H_Image
#define H_Image
#include <string>

class Image
{
	bool m_hasAlpha;
	bool m_hasCompletedWithNoErrors = true;
	int m_sizeOfImage;
	uint m_textureID;

	int m_width, m_height;
	void *m_textureImage = 0;

	static uint m_previouslyBindedTextureID;

public:
	Image(bool isOk = false);
	Image(int width, int height, bool hasAlpha, void *textureImage, int sizeOfImage);
	Image(const Image& cpy);

	~Image();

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

	void PrepareTexture();

	void BindTexture();

	uint GetTextureID();
};

#endif
