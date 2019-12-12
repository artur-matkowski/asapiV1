#ifndef H_TextureStream
#define H_TextureStream
#include <mutex>
#include <thread>
#include "ImageDataBuilder.hpp"
#include "ComponentBase.hpp"
#include <map>

#include "OpenGL.hpp"


#define CHANNELS_PER_COLOR 4
#define PACKAGESIZE 64*1024

using std::mutex;
using std::thread;

class TextureStream: public Component<TextureStream>
{
	bool isDirty = true;
	mutex isDirtyMut;
	bool GetIsDirty();
	void SetIsDirty(bool value);

	bool isInLoop = true;
	mutex isInLoopMut;
	bool GetIsInLoop();
	void SetIsInLoop(bool value);

	int port;

	unsigned char* m_buffOpenGL = new unsigned char[CHANNELS_PER_COLOR]{0, 0, 0, 255};
	int m_width = 1;
	int m_height = 1;
	int m_buffOpenGLsize = -1;
	mutex buffOpenGLmutex;
	//mutex buffNetworkMutex;

	thread* th;
	void ListeningThreadFunc();



	GLint magSamplerMode = GL_NEAREST;
	GLint minSamplerMode = GL_NEAREST;

	uint m_textureID;

	friend class ResourceManagerSystem;
public:
	TextureStream(int UdpPort);
	~TextureStream();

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
