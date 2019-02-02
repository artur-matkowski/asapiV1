#ifndef H_OGLE
#define H_OGLE
#include <map>
#include <vector>
#include <chrono>

#include "GameObject.hpp"
#include "Renderer.hpp"
#include "Gauge.hpp"
#include "Freetype.hpp"

#include <iostream>
#include <stdlib.h> //Needed for "exit" function
#include <unistd.h>
#include <libgen.h>

//Include OpenGL header files, so that we can use OpenGL
#ifdef __APPLE__
#include <OpenGL/OpenGL.h>
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

using std::map;
using std::vector;
using std::pair;

enum eEventType { KEYBORDEVENT, MOUSEEVENT, MOUSEMOVEMENTPASSIVE, MOUSEMOVEMENTACTIVE };

class OGLESYSTEMS
{
private:
	GameObject 				root3D, 
							root2D;
	std::chrono::time_point<std::chrono::system_clock> 
							timeStamp;
	Renderer* 				renderer = 0;
	freetype::font_data 	our_font;

	OGLESYSTEMS();
	static OGLESYSTEMS& getobj();


	static void drawScene();
	static void update(int value);
	static void initRendering();
public:
	static void init(int argc, char ** argv, int width, int height, const char* windowName);

	static void pushNodeTo2DHierarchy(GameObject* go);
	static void pushNodeTo3DHierarchy(GameObject* go);

	static void start(int miliseconds);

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
		void invokeEvent(eEventType e, EVENTDATABASE * data);
	};
	static EVENT EventSystem;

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
