#include "GameObject.hpp"
#include "Renderer.hpp"
#include "Gauge.hpp"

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

	OGLESYSTEMS::init(argc, argv, 600, 1024, "OGLE by Artur Matkowski");
	OGLESYSTEMS::start(25);

	return 0;
}









