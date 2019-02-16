#ifndef H_OGLE
#define H_OGLE


#include <map>
#include <vector>
#include <chrono>

#include "GameObject.hpp"
#include "Renderer.hpp"
#include "Gauge.hpp"
#include "Materials.hpp"
#include "Toggle.hpp"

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

#endif
