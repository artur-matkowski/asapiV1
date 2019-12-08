#include "Profiler.hpp"
#include "Log.hpp"
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <strings.h>

char PROFILER_SYSTEM::msg[512];

float PROFILER_SYSTEM::frameMs = 0.0f;
float PROFILER_SYSTEM::maxFrameMs = 0.0f;
float PROFILER_SYSTEM::minFrameMs = 10000.0f;

int PROFILER_SYSTEM::uniformsUpdatesPerFrame = 0;
int PROFILER_SYSTEM::maxUniformsUpdatesPerFrame = 0;
int PROFILER_SYSTEM::minUniformsUpdatesPerFrame = 100000;

int PROFILER_SYSTEM::textureSwitchesPerFrame = 0;
int PROFILER_SYSTEM::maxTextureSwitchesPerFrame = 0;
int PROFILER_SYSTEM::minTextureSwitchesPerFrame = 100000;


#define FORMAT "{\n\"frameMs\": %.6f,\n\"maxFrameMs\": %.6f,\n\"minFrameMs\": %.6f,\n\"uniformsUpdatesPerFrame\": %d,\n\"maxUniformsUpdatesPerFrame\": %d,\n\"minUniformsUpdatesPerFrame\": %d,\n\"textureSwitchesPerFrame\": %d,\n\"maxTextureSwitchesPerFrame\": %d,\n\"minTextureSwitchesPerFrame\": %d\n}\n"


void PROFILER_SYSTEM::compileDataAfterFrame()
{
	if( frameMs > maxFrameMs)
		maxFrameMs = frameMs;
	if( frameMs < minFrameMs)
		minFrameMs = frameMs;


	if( uniformsUpdatesPerFrame > maxUniformsUpdatesPerFrame)
		maxUniformsUpdatesPerFrame = uniformsUpdatesPerFrame;
	if( uniformsUpdatesPerFrame < minUniformsUpdatesPerFrame)
		minUniformsUpdatesPerFrame = uniformsUpdatesPerFrame;


	if( textureSwitchesPerFrame > maxTextureSwitchesPerFrame)
		maxTextureSwitchesPerFrame = textureSwitchesPerFrame;
	if( textureSwitchesPerFrame < minTextureSwitchesPerFrame)
		minTextureSwitchesPerFrame = textureSwitchesPerFrame;

	bzero(msg, 512);
	sprintf(msg, FORMAT
		,frameMs
		,maxFrameMs
		,minFrameMs
		,uniformsUpdatesPerFrame
		,maxUniformsUpdatesPerFrame
		,minUniformsUpdatesPerFrame
		,textureSwitchesPerFrame
		,maxTextureSwitchesPerFrame
		,minTextureSwitchesPerFrame);

	Debug::Trace << msg << std::endl;


	uniformsUpdatesPerFrame = 0;
	textureSwitchesPerFrame = 0;
}


void UdpWrite(const char * buff, int buffsize, const char* host, int port)
{
	struct sockaddr_in si_other;
    int s;
    unsigned int slen = sizeof(sockaddr_in);

    //int buffLength = buff.size() + 1;
    //char msg[buffsize] = {0};
    //strcpy(msg, buff.c_str());

    if ( (s=socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP)) == -1)
    {
    	Debug::Trace(DebugLevel::ERROR) << "Creating socket" << std::endl;
		exit(-1);
    }

    memset((char *) &si_other, 0, sizeof(si_other));
    si_other.sin_family = AF_INET;
    si_other.sin_port = htons(port);

    if (inet_aton(host , &si_other.sin_addr) == 0) 
    {
    	Debug::Trace(DebugLevel::ERROR) << "inet_aton() failed" << std::endl;
        exit(-1);
    }

    //send the message
    if (sendto(s, buff, buffsize , 0 , (struct sockaddr *) &si_other, slen)==-1)
    {
		Debug::Trace(DebugLevel::ERROR) << "sendto() Error while sending udp msg: {"<< buff <<"} to {"<< host <<":"<< port <<"}" << std::endl;
		exit(-1);
    }

    close(s);
}


void PROFILER_SYSTEM::compileDataAfterFrame(const char* IP, int port)
{
	if( frameMs > maxFrameMs)
		maxFrameMs = frameMs;
	if( frameMs < minFrameMs)
		minFrameMs = frameMs;


	if( uniformsUpdatesPerFrame > maxUniformsUpdatesPerFrame)
		maxUniformsUpdatesPerFrame = uniformsUpdatesPerFrame;
	if( uniformsUpdatesPerFrame < minUniformsUpdatesPerFrame)
		minUniformsUpdatesPerFrame = uniformsUpdatesPerFrame;


	if( textureSwitchesPerFrame > maxTextureSwitchesPerFrame)
		maxTextureSwitchesPerFrame = textureSwitchesPerFrame;
	if( textureSwitchesPerFrame < minTextureSwitchesPerFrame)
		minTextureSwitchesPerFrame = textureSwitchesPerFrame;

	bzero(msg, 512);
	sprintf(msg, FORMAT
		,frameMs
		,maxFrameMs
		,minFrameMs
		,uniformsUpdatesPerFrame
		,maxUniformsUpdatesPerFrame
		,minUniformsUpdatesPerFrame
		,textureSwitchesPerFrame
		,maxTextureSwitchesPerFrame
		,minTextureSwitchesPerFrame);

	UdpWrite(msg, strlen(msg), IP, port);


	uniformsUpdatesPerFrame = 0;
	textureSwitchesPerFrame = 0;
}
