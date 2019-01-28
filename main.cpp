#include "GameObject.hpp"
#include "Renderer.hpp"
#include "Gauge.hpp"
#include "Toggle.hpp"

#define DEBUG
#include "../C-Logger/inc/LOG.hpp"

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
#include "OGLE.hpp"

using namespace std;





int main(int argc, char** argv) {

	OGLESYSTEMS::init(argc, argv, 1024, 600, "OGLE by Artur Matkowski");

	GameObject* GaugeRoot = new GameObject("GaugeRoot");
	GaugeRoot->AddComponent(new Gauge());
	GaugeRoot->GetTransformation().Move2DBy(Vector2f(800.0f, 300.0f));

	OGLESYSTEMS::pushNodeTo2DHierarchy(GaugeRoot);


	GameObject* ToggleRoot = new GameObject("ToggleRoot");
	ToggleRoot->AddComponent(new Toggle());
	//ToggleRoot->AddComponent(new CircleColider(Vector3f(64.0, 32.0, 0.0), 30));
	ToggleRoot->AddComponent(new BoxColider(Vector3f(0.0, 32.0, 0.0), Vector3f(128.0, 32.0, 0.0), 30));
	ToggleRoot->GetTransformation().Move2DBy(Vector2f(500.0f, 256.0f));

	GameObject* ToggleRoot2 = new GameObject("ToggleRoot2");
	ToggleRoot2->AddChild(ToggleRoot);
	//ToggleRoot2->GetTransformation().Rotate2DBy(30.0f);

	OGLESYSTEMS::pushNodeTo2DHierarchy(ToggleRoot2);




	OGLESYSTEMS::start(25);

	return 0;
}









