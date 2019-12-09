#ifndef H_Profiler
#define H_Profiler
#include "stdlib.h"
#include "stdio.h"
#include "string.h"
#include "sys/times.h"
#include "sys/vtimes.h"

//#define PROFILER_ACTIVE

class PROFILER_SYSTEM
{
	static char msg[512];
public:
	static float frameMs;
	static float maxFrameMs;
	static float minFrameMs;

	static int uniformsUpdatesPerFrame;
	static int maxUniformsUpdatesPerFrame;
	static int minUniformsUpdatesPerFrame;

	static int textureSwitchesPerFrame;
	static int maxTextureSwitchesPerFrame;
	static int minTextureSwitchesPerFrame;

	static void compileDataAfterFrame();
	static void compileDataAfterFrame(const char* IP, int port);
};


#ifdef PROFILER_ACTIVE

#define UNIFORMUPDATE() 					++PROFILER_SYSTEM::uniformsUpdatesPerFrame
#define TEXTURESWITCH() 					++PROFILER_SYSTEM::textureSwitchesPerFrame
#define FRAMEMS(sec) 						PROFILER_SYSTEM::frameMs = sec
#define COMPILEPROFILEDATA(IP, PORT)		PORT==-1 ? PROFILER_SYSTEM::compileDataAfterFrame() : PROFILER_SYSTEM::compileDataAfterFrame(IP, PORT)

#else

#define UNIFORMUPDATE() 		
#define TEXTURESWITCH() 		
#define FRAMEMS(sec) 			
#define COMPILEPROFILEDATA(IP, PORT)

#endif

/*
static clock_t lastCPU, lastSysCPU, lastUserCPU;
static int numProcessors;

void init(){
    FILE* file;
    struct tms timeSample;
    char line[128];

    lastCPU = times(&timeSample);
    lastSysCPU = timeSample.tms_stime;
    lastUserCPU = timeSample.tms_utime;

    file = fopen("/proc/cpuinfo", "r");
    numProcessors = 0;
    while(fgets(line, 128, file) != NULL){
        if (strncmp(line, "processor", 9) == 0) numProcessors++;
    }
    fclose(file);
}

double getCurrentValue(){
    struct tms timeSample;
    clock_t now;
    double percent;

    now = times(&timeSample);
    if (now <= lastCPU || timeSample.tms_stime < lastSysCPU ||
        timeSample.tms_utime < lastUserCPU){
        //Overflow detection. Just skip this value.
        percent = -1.0;
    }
    else{
        percent = (timeSample.tms_stime - lastSysCPU) +
            (timeSample.tms_utime - lastUserCPU);
        percent /= (now - lastCPU);
        percent /= numProcessors;
        percent *= 100;
    }
    lastCPU = now;
    lastSysCPU = timeSample.tms_stime;
    lastUserCPU = timeSample.tms_utime;

    return percent;
}
*/
#endif