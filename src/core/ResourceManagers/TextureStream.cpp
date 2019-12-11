#include "TextureStream.hpp"
#include "Log.hpp"
#include <arpa/inet.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <turbojpeg.h>


TextureStream::TextureStream(int UdpPort):
	port(UdpPort)
{
	glGenTextures(1, &m_textureID);

    th = new thread(&TextureStream::ListeningThreadFunc, this);
}

bool TextureStream::GetIsDirty()
{
	bool ret;
	isDirtyMut.lock();
	ret = isDirty;
	isDirtyMut.unlock();
	return ret;
}
void TextureStream::SetIsDirty(bool value)
{
	isDirtyMut.lock();
	isDirty = value;
	isDirtyMut.unlock();
}

bool TextureStream::GetIsInLoop()
{
	bool ret;
	isInLoopMut.lock();
	ret = isInLoop;
	isInLoopMut.unlock();
	return ret;
}
void TextureStream::SetIsInLoop(bool value)
{
	isInLoopMut.lock();
	isInLoop = value;
	isInLoopMut.unlock();
}



TextureStream::~TextureStream()
{
	{
		glDeleteTextures(1, &m_textureID);
		SetIsInLoop(false);
	}
}


void TextureStream::BindTexture()
{
	//TODO texture binding
	//LOG_DEBUG("prev tex ID:%d, current tex ID:%d", m_previouslyBindedTextureID, m_textureID);
	//if(m_previouslyBindedTextureID != m_textureID)
	{
		if(GetIsDirty())
		{

		//Debug::Trace << "updating jpg " << std::endl;
			glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

			glBindTexture(GL_TEXTURE_2D, m_textureID);
			//m_previouslyBindedTextureID = m_textureID;


			buffOpenGLmutex.lock();

			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, m_width,
		             m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE,
		             m_buffOpenGL);

			SetIsDirty(false);
			buffOpenGLmutex.unlock();

		}
		else
		{		
		//Debug::Trace << "binding jpg " << std::endl;	
			glBindTexture(GL_TEXTURE_2D, m_textureID);
			//m_previouslyBindedTextureID = m_textureID;
		}

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minSamplerMode);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magSamplerMode);
	}
}

void TextureStream::SendTextureToGPU(int width, int height, void *textureImage)
{
	/*
    m_width = width;
    m_height = height;

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	
	glBindTexture(GL_TEXTURE_2D, m_textureID);
	m_previouslyBindedTextureID = m_textureID;

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width,
             height, 0, GL_RGBA, GL_UNSIGNED_BYTE,
             textureImage);
             */
}

void TextureStream::SetSamplerMode(GLint min, GLint mag)
{
	minSamplerMode = min;
	magSamplerMode = mag;
}


void TextureStream::ListeningThreadFunc()
{
	unsigned char * tmp;
	int jpegSubsamp, width, height, s;
	struct sockaddr_in si_me;
	unsigned char* decompressionBuffer = new unsigned char[CHANNELS_PER_COLOR];
	int decompressionBufferSize = CHANNELS_PER_COLOR;
	unsigned char buffNetwork[PACKAGESIZE];
	tjhandle _jpegDecompressor = tjInitDecompress();

	if ((s=socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP)) == -1)
	{
		Debug::Trace(DebugLevel::ERROR) << "Creating socket on port" << port << std::endl;
		return;
	}

	// zero out the structure
	memset((char *) &si_me, 0, sizeof(si_me));

	si_me.sin_family = AF_INET;
	si_me.sin_port = htons(port);
	si_me.sin_addr.s_addr = htonl(INADDR_ANY);

	//bind socket to port
	if( bind(s , (struct sockaddr*)&si_me, sizeof(si_me) ) == -1)
	{
		Debug::Trace(DebugLevel::ERROR) << "Binding socket on port" << port << std::endl;
		return;
	}

	Debug::Trace(DebugLevel::INFO) << "Listening for udp jpeg stream on port " << port << std::endl;

	while( GetIsInLoop() )
	{
		struct sockaddr_in si_other;

		//LOG_DEBUG("Waiting for data...", 0);
	    fflush(stdout);

		unsigned int slen = sizeof(sockaddr_in);


	    //try to receive some data, this is a blocking call

		//buffNetworkMutex.lock();
		int size = recvfrom(s, buffNetwork, PACKAGESIZE, 0, (struct sockaddr *) &si_other, &slen);
		
		Debug::Trace << "recived jpg " << std::endl;

		tjDecompressHeader2(_jpegDecompressor, buffNetwork, size, &width, &height, &jpegSubsamp);

		if(decompressionBufferSize < width * height * CHANNELS_PER_COLOR)
		{
			decompressionBufferSize = width * height * CHANNELS_PER_COLOR;
			delete decompressionBuffer;
			decompressionBuffer = new unsigned char[decompressionBufferSize];
		}

		int result = tjDecompress2(_jpegDecompressor, buffNetwork, size, decompressionBuffer, width, 0/*pitch*/, height, TJPF_RGBA, TJFLAG_ACCURATEDCT);


		buffOpenGLmutex.lock();
		if(decompressionBufferSize != m_width * m_height * CHANNELS_PER_COLOR)
		{
			m_width = width;
			m_height = height;
			delete m_buffOpenGL;
			m_buffOpenGL = new unsigned char[decompressionBufferSize];
		}

		tmp = decompressionBuffer;
		decompressionBuffer = m_buffOpenGL;
		m_buffOpenGL = tmp;
		SetIsDirty(true);
		buffOpenGLmutex.unlock();
		//buffNetworkMutex.unlock();


		if (size == -1)
		{
			Debug::Trace(DebugLevel::ERROR) << "recvfrom2" << std::endl;
		}
	}
}