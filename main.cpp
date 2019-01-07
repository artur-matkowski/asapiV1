#include "GameObject.hpp"
#include "Renderer.hpp"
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

using namespace std;

GameObject root3D, root2D;
Image *img;

//Called when a key is pressed
void handleKeypress(unsigned char key, //The key that was pressed
					int x, int y) {    //The current mouse coordinates
	switch (key) {
		case 27: //Escape key
			exit(0); //Exit the program
			break;
		case 'a':
			root3D.GetTransformation().RotateBy(Vector3f(0.0f, 10.0f, 0.0f));
			root2D.GetTransformation().Move2DBy(Vector2f(0.0f, 10.0f));
			break;
		case 'd':
			root3D.GetTransformation().RotateBy(Vector3f(0.0f, -10.0f, 0.0f));
			root2D.GetTransformation().Move2DBy(Vector2f(0.0f, -10.0f));
			break;
		case 's':
			root3D.GetTransformation().RotateBy(Vector3f(10.0f, 0.0f, 0.0f));
			root2D.GetTransformation().Move2DBy(Vector2f(10.0f, 0.0f));
			break;
		case 'w':
			root3D.GetTransformation().RotateBy(Vector3f(-10.0f, 0.0f, 0.0f));
			root2D.GetTransformation().Move2DBy(Vector2f(-10.0f, 0.0f));
			break;
	}
}

//Initializes 3D rendering
void initRendering() {
	//Makes 3D drawing work when something is in front of something else
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_NORMALIZE);
	glEnable(GL_COLOR_MATERIAL);


	BoxBuilder builder;
	Mesh m;
	
	MeshFactory::Build(&m, builder);
	root3D.AddComponent(new Mesh(m));
	root3D.GetTransformation().MoveBy(Vector3f(1.0f, 0.0f, -5.0f));
	root3D.color = Vector3f(1.0, 0.0, 0.0);
	//root3D.GetTransformation().Rotate(Vector3f(0.0f, 45.0f, 30.0f));
	//m.Print();

	root2D.AddComponent(new Mesh2D(512, 300));
	root2D.GetTransformation().Move2DBy(Vector2f(0.0f, 0.0f));
	root2D.GetTransformation().Rotate2DBy(45);
	root2D.color = Vector3f(0.0, 0.0, 1.0);

	GameObject* gui = new GameObject(&root2D);
	gui->AddComponent(new Mesh2D(512, 300));
	gui->GetTransformation().Move2DBy(Vector2f(0.0f, 0.0f));
	gui->GetPivotTransformation().Move2DBy(Vector2f(256.0f, 150.0f));
	//guigo.GetTransformation().Rotate2DBy(45);
	gui->color = Vector3f(1.0, 1.0, 1.0);


	Texture* tex = new Texture("logo.png");
	gui->AddComponent(tex);
	if(! tex->GetTexture().LoadedOk())
	{
		fprintf(stderr, "\nTexture loading error");
		fflush(stderr);
	}
	tex->GetTexture().PrepareTexture();


    ImageConstructor* imgConstructor = new pngConstructor("logo.png");
    img = new Image(ImageBuilder::BuildImage(imgConstructor));
    delete imgConstructor;
    img->PrepareTexture();

}

//Called when the window is resized
void handleResize(int w, int h) {
	//Tell OpenGL how to convert from coordinates to pixel values
	glViewport(0, 0, w, h);
	
	glMatrixMode(GL_PROJECTION); //Switch to setting the camera perspective
	
	//Set the camera perspective
	glLoadIdentity(); //Reset the camera

	gluPerspective(45.0,                  //The camera angle
				   (double)1024 / (double)600, //The width-to-height ratio
				   1.0,                   //The near z clipping coordinate
				   200.0);  
}

//Draws the 3D scene
void drawScene() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glPolygonMode( GL_FRONT_AND_BACK, GL_FILL );

	Renderer r(1024 , 600);
	glEnable(GL_DEPTH_TEST);
	r.Render3D(root3D);

	glDisable(GL_DEPTH_TEST);
	r.Render2D(root2D);

	glutSwapBuffers(); //Send the 3D scene to the screen
}


void update(int value) {
	glutPostRedisplay(); //Tell GLUT that the display has changed
	
	//Tell GLUT to call update again in 25 milliseconds

	root2D.GetChild(0)->GetTransformation().Rotate2DBy(1);

	glutTimerFunc(25, update, 0);
}
void mouseClicks(int button, int state, int x, int y)
{
	printf("x: %d\ty: %d\n", x, y);
	fflush(stdout);
	root2D.GetTransformation().Move2DTo(Vector2f(x, y));

	
	glutPostRedisplay(); //Tell GLUT that the display has changed
}


int main(int argc, char** argv) {

	//Initialize GLUT
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(1024, 600); //Set the window size
	
	//Create the window
	glutCreateWindow("Basic Shapes - videotutorialsrock.com");

	char result[256] = {0}, *path;
	ssize_t count = readlink("/proc/self/exe", result, 256);
	if (count != -1)
	{
		path = dirname(result);
	}

	LOG_INFO("Starting up as: %s from directory: %s", argv[0], path);
	LOG_INFO("OpenGL version: %s", glGetString(GL_VERSION));


	initRendering(); //Initialize rendering

	
	//Set handler functions for drawing, keypresses, and window resizes
	glutDisplayFunc(drawScene);
	glutKeyboardFunc(handleKeypress);
	glutReshapeFunc(handleResize);
	glutMouseFunc(mouseClicks);
	
	glutTimerFunc(25, update, 0); //Add a timer
	
	glutMainLoop(); //Start the main loop.  glutMainLoop doesn't return.
	return 0; //This line is never reached
}









