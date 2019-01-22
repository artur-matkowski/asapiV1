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
/*
	BoxBuilder builder;
	Mesh m;
	
	MeshFactory::Build(&m, builder);
	OGLESYSTEMS::getobj().root3D.AddComponent(new Mesh(m));
	OGLESYSTEMS::getobj().root3D.GetTransformation().MoveBy(Vector3f(1.0f, 0.0f, -5.0f));
	OGLESYSTEMS::getobj().root3D.color = Vector3f(1.0, 0.0, 0.0);
	//root3D.GetTransformation().Rotate(Vector3f(0.0f, 45.0f, 30.0f));
	//m.Print();

	OGLESYSTEMS::getobj().root2D.AddComponent(new Mesh2D(512, 300));
	OGLESYSTEMS::getobj().root2D.GetTransformation().Move2DBy(Vector2f(0.0f, 300.0f));
	//root2D.GetTransformation().Rotate2DBy(45);
	OGLESYSTEMS::getobj().root2D.color = Vector3f(0.0, 0.0, 0.0);
*/
	GameObject* GaugeRoot = new GameObject("GaugeRoot");
	GaugeRoot->AddComponent(new Gauge());

	OGLESYSTEMS::pushNodeTo2DHierarchy(GaugeRoot);


	GameObject* ToggleRoot = new GameObject("ToggleRoot");
	ToggleRoot->AddComponent(new Toggle());

	OGLESYSTEMS::pushNodeTo2DHierarchy(ToggleRoot);




	OGLESYSTEMS::start(25);

	return 0;
}









