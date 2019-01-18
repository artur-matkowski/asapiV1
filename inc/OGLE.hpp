#ifndef H_OGLE
#define H_OGLE
#include <map>
#include <vector>

#include "GameObject.hpp"
#include "Renderer.hpp"
#include "Gauge.hpp"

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

enum eEventType { KEYBORDEVENT, MOUSEEVENT };

class OGLESYSTEMS
{
private:
	GameObject root3D, root2D;

	OGLESYSTEMS();
	static OGLESYSTEMS& getobj();


	static void drawScene();
	static void update(int value);
	static void initRendering();
public:
	static void init(int argc, char ** argv, int height, int width, const char* windowName);

	static void start(int miliseconds);

///////////////////////SYSTEMS///////////////////////
	class EVENT
	{
	public:
		class EVENTDATABASE
		{};

		typedef void (*eventFunc)(EVENTDATABASE &);
	protected:
		std::map<eEventType, vector<eventFunc>> eventMap;

	public:

		void registerEvent(eEventType et, eventFunc ef );
		void invokeEvent(eEventType e, EVENTDATABASE & data);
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
