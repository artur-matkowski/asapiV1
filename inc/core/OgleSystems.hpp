#ifndef H_OGLESYSTEMS
#define H_OGLESYSTEMS

#include <map>
#include <vector>
#include <chrono>

#include "Materials.hpp"
#include "GameObject.hpp"
#include "Renderer.hpp"
#include "ResourceManagerSystem.hpp"
#include "EventMap.hpp"
#include "MonoStableButton.hpp"
#include "Profiler.hpp"

#include <iostream>
#include <stdlib.h> //Needed for "exit" function
#include <unistd.h>
#include <libgen.h>


using std::map;
using std::vector;
using std::pair;

enum eEventType { KEYBORDEVENT, MOUSEEVENT, MOUSEMOVEMENTPASSIVE, MOUSEMOVEMENTACTIVE, ONUPDATE, ONAWAKE, eventCounter };

class OGLESYSTEMS
{
private:
	GameObject 				root3D, 
							root2D;
	std::chrono::time_point<std::chrono::system_clock> 
							timeStamp;
	Renderer* 				renderer = 0;

	string					pathToExeFolder;
	string					pathToAssetFolder;

	char IP[32] = {0};
	int port = -1;


	OGLESYSTEMS();
	static OGLESYSTEMS& getobj();


	static void drawScene();
	static void onAwake(int value);
	static void update(int value);
	static void initRendering();
public:
	static void init(int argc, char ** argv, int width, int height, const char* windowName, const char* assetFolderPath = 0);

	static void pushNodeTo2DHierarchy(GameObject* go);
	static void pushNodeTo3DHierarchy(GameObject* go);

	static string getPathToExeFolder();
	static string getPathToAssetFolder();

	static void start(float fpsLimiter);

	static Renderer* getRenderer();

///////////////////////SYSTEMS///////////////////////

	static EventMap<int> EventSystem;
	static vector<ComponentBase*> UpdatableComponents;
	static vector<ComponentBase*> AwakableComponents;

	static ResourceManagerSystem resourceManagerSystem;

	static void ProvideProfilingOptions(const char* IP, const int port);
};

class MouseEventData : public EVENTDATABASE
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

	virtual int sizeofMe()
	{
		return sizeof(MouseEventData);
	}
};

class NestedEventData : public EVENTDATABASE
{
public:
	EVENTDATABASE * eventData; 

	NestedEventData(EVENTDATABASE * _eventData)
		:eventData(_eventData)
	{}
};

class MouseMoutionData : public EVENTDATABASE
{
public:
	int x;
	int y;

	MouseMoutionData(int _x, int _y)
		:x(_x)
		,y(_y)
	{}

	virtual int sizeofMe()
	{
		return sizeof(MouseMoutionData);
	}
};

class KeyboardEventData : public EVENTDATABASE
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

	virtual int sizeofMe()
	{
		return sizeof(KeyboardEventData);
	}

};

#endif