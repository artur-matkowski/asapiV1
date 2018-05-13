#ifndef SYSTEMS
#define SYSTEMS
#include <vector>
#include "Systems/OpenGLRendererSystem.hpp"
#include "GameObject.hpp"

using namespace std;

class SystemsInitData
{

};

class Systems
{
	//EventSystem

	OpenGLRenderer * m_rendererSystem;

	//PhysicsSystem

	//GUISystem


	static Systems* m_ref;

public:


	static bool init(SystemsInitData * initData);

	static void run();

	static void cleanUp();

	static OpenGLRenderer& getRendererSystem();


	~Systems();
private:
	Systems();
};

#endif