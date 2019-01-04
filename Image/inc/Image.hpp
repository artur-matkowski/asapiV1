#ifndef H_Image
#define H_Image
#include <string>
#include <GL/glut.h>

class Image
{
	bool m_hasAlpha;
	bool m_hasCompletedWithNoErrors = true;
	int m_sizeOfImage;
	GLuint m_textureID;

	int m_width, m_height;
	GLubyte *m_textureImage = 0;

	static GLuint m_previouslyBindedTextureID;

public:
	Image(bool isOk = false);
	Image(int width, int height, bool hasAlpha, GLubyte *textureImage, int sizeOfImage);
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

	void PrepareTexture()
	{
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		
		BindTexture();


		printf("\nPreparing Texture ID:%d\n", m_textureID);

		glTexImage2D(GL_TEXTURE_2D, 0, 4, m_width,
                 m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                 m_textureImage);
	}

	void BindTexture()
	{
		if(m_previouslyBindedTextureID != m_textureID)
		{
			printf("\nBinding Texture ID:%d\n", m_textureID);
			glBindTexture(GL_TEXTURE_2D, m_textureID);
			m_previouslyBindedTextureID = m_textureID;
		}
	}
};

#endif
