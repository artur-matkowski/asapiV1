#ifndef H_OGLESYSTEMS
#define H_OGLESYSTEMS

#include <map>
#include <vector>
#include <chrono>

#include "Materials.hpp"
#include "GameObject.hpp"
#include "Renderer.hpp"
#include "ResourceManagerSystem.hpp"


#include <iostream>
#include <stdlib.h> //Needed for "exit" function
#include <unistd.h>
#include <libgen.h>


using std::map;
using std::vector;
using std::pair;

enum eEventType { KEYBORDEVENT, MOUSEEVENT, MOUSEMOVEMENTPASSIVE, MOUSEMOVEMENTACTIVE, eventCounter };

class OGLESYSTEMS
{
private:
	GameObject 				root3D, 
							root2D;
	std::chrono::time_point<std::chrono::system_clock> 
							timeStamp;
	Renderer* 				renderer = 0;

	string					pathToExeFolder;


	OGLESYSTEMS();
	static OGLESYSTEMS& getobj();


	static void drawScene();
	static void onAwake(int value);
	static void update(int value);
	static void initRendering();
public:
	static void init(int argc, char ** argv, int width, int height, const char* windowName);

	static void pushNodeTo2DHierarchy(GameObject* go);
	static void pushNodeTo3DHierarchy(GameObject* go);

	static string getPathToExeFolder();

	static void start(float fpsLimiter);

	static Renderer* getRenderer();

///////////////////////SYSTEMS///////////////////////
///////////////////////EVENT///////////////////////
	class EVENT
	{
	public:
		class EVENTDATABASE
		{};

		typedef void (*eventFunc)(EVENTDATABASE *, void* target);
	protected:
		std::map<eEventType, vector<pair<eventFunc, void*>>> eventMap;

	public:

		void registerEvent(eEventType et, eventFunc ef, void* target);
		void unRegisterEvent(eEventType et, eventFunc ef, void* target);
		void invokeEvent(eEventType e, EVENTDATABASE * data);
	};
	static EVENT EventSystem;



///////////////////////DEBUGINFO///////////////////////
	class DEBUGINFO
	{
		SharedPtr<font_data> 	our_font;
		float timer = 0.0;
		float refreshRate = 0.5;

		public:
		float FPS;
		string ramTotal;
		string vramTotal;
		string vramMalloc_total;
		string vramMalloc;
		string vramReloc_total;
		string vramReloc;

//#define NO_DEBUG_INFO

		std::string exec(const char* cmd) {
		    char buffer[128];
		    std::string result;
		    FILE* pipe = popen(cmd, "r");
		    if (!pipe) 
		    	throw std::runtime_error("popen() failed!");

		    while (!feof(pipe)) {
		        if (fgets(buffer, 128, pipe))
		        {
		          	result += buffer;
		        }
		    }
		    pclose(pipe);
		    return result;
		}

		void OnAwake()
		{
#ifdef NO_DEBUG_INFO
			our_font = resourceManagerSystem.ObtainFontData("Test.ttf", 12);

			LOG_DEBUG("INITIALIZING PERFORMANCE TEXT", 0);

			#ifdef __arm__
			ramTotal = exec("vcgencmd get_mem arm");
			vramTotal = exec("vcgencmd get_mem gpu");
			#endif
#endif
		}

		void update(float deltaTime)
		{
#ifdef NO_DEBUG_INFO
			timer += deltaTime;

			if(timer < refreshRate)
				return;

			timer -= refreshRate;

			FPS = 1.0/(float)deltaTime;

			#ifdef __arm__
			vramMalloc_total = exec("vcgencmd get_mem malloc_total");
			vramMalloc = exec("vcgencmd get_mem malloc");
			vramReloc_total = exec("vcgencmd get_mem reloc_total");
			vramReloc = exec("vcgencmd get_mem reloc:");
			#endif
#endif
		}

		void render()
		{
#ifdef NO_DEBUG_INFO
			glPushMatrix();
			glScalef(1.0, -1.0, 1.0);			
			glColor3f(1.0, 1.0, 1.0);
			float y = -16;

			freetype::print(*our_font, 5, y+=16, "FPS %.2f", FPS);

			#ifdef __arm__
			freetype::print(*our_font, 5, y+=16, OGLESYSTEMS::DebugInfo.ramTotal.c_str());
			freetype::print(*our_font, 5, y+=16, OGLESYSTEMS::DebugInfo.vramTotal.c_str());

			freetype::print(*our_font, 5, y+=16, OGLESYSTEMS::DebugInfo.vramMalloc_total.c_str());
			freetype::print(*our_font, 5, y+=16, OGLESYSTEMS::DebugInfo.vramMalloc.c_str());
			freetype::print(*our_font, 5, y+=16, OGLESYSTEMS::DebugInfo.vramReloc_total.c_str());
			freetype::print(*our_font, 5, y+=16, OGLESYSTEMS::DebugInfo.vramReloc.c_str());
			#endif
			glPopMatrix(); 
#endif
		}
	};
	static DEBUGINFO DebugInfo;
	static ResourceManagerSystem resourceManagerSystem;
};

class MouseEventData : public OGLESYSTEMS::EVENT::EVENTDATABASE
{
public:
	int button;
	int state;
	int x;
	int y;

	MouseEventData(int _button, int _state, int _x, int _y)
		:button(_button)
		,state(_state)
		,x(_x)
		,y(_y)
	{}
};

class NestedEventData : public OGLESYSTEMS::EVENT::EVENTDATABASE
{
public:
	OGLESYSTEMS::EVENT::EVENTDATABASE * eventData; 

	NestedEventData(OGLESYSTEMS::EVENT::EVENTDATABASE * _eventData)
		:eventData(_eventData)
	{}
};

class MouseMoutionData : public OGLESYSTEMS::EVENT::EVENTDATABASE
{
public:
	int x;
	int y;

	MouseMoutionData(int _x, int _y)
		:x(_x)
		,y(_y)
	{}
};

class KeyboardEventData : public OGLESYSTEMS::EVENT::EVENTDATABASE
{
public:
	unsigned char key;
	int x;
	int y;

	KeyboardEventData(unsigned char _key, int _x, int _y)
		:key(_key)
		,x(_x)
		,y(_y)
	{}

};

#endif