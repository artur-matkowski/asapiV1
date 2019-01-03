#include "GameObject.hpp"


#include <iostream>
#include <stdlib.h> //Needed for "exit" function

//Include OpenGL header files, so that we can use OpenGL
#ifdef __APPLE__
#include <OpenGL/OpenGL.h>
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

using namespace std;

GameObject go, guigo;

//Called when a key is pressed
void handleKeypress(unsigned char key, //The key that was pressed
					int x, int y) {    //The current mouse coordinates
	switch (key) {
		case 27: //Escape key
			exit(0); //Exit the program
			break;
		case 'a':
			go.transform.Rotate(Vector3f(0.0f, 10.0f, 0.0f));
			break;
		case 'd':
			go.transform.Rotate(Vector3f(0.0f, -10.0f, 0.0f));
	}
}

//Initializes 3D rendering
void initRendering() {
	//Makes 3D drawing work when something is in front of something else
	glEnable(GL_DEPTH_TEST);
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

	//Clear information from last draw
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glPolygonMode( GL_FRONT_AND_BACK, GL_LINE );
	//glPolygonMode( GL_FRONT_AND_BACK, GL_FILL );
/*
	//glFrustum(0.0, 5.0, 0.0, 5.0, 0, 5.0);
	glMatrixMode(GL_MODELVIEW); //Switch to the drawing perspective
	glLoadIdentity(); //Reset the drawing perspective

	glPushMatrix();
	glOrtho(0, 1024, 0, 600, 1, -1);
	guigo.Render2D();
	glPopMatrix();
	glPopMatrix();

	go.Render();
	
	glPopMatrix(); //Undo the move to the center of the pentagon

*/
glMatrixMode(GL_PROJECTION);
glLoadIdentity();
gluPerspective( 45.0f, (GLfloat)1024/(GLfloat)600, 1, 200);
glMatrixMode(GL_MODELVIEW);
glLoadIdentity();

	go.Render();

glMatrixMode(GL_PROJECTION);
glLoadIdentity();
gluPerspective( 22.5f, 1, 1, 200);
glMatrixMode(GL_MODELVIEW);
glLoadIdentity();
glOrtho(0, 1024, 0, 600, 1, -1);
guigo.Render2D();


	glutSwapBuffers(); //Send the 3D scene to the screen
}


void update(int value) {
	glutPostRedisplay(); //Tell GLUT that the display has changed
	
	//Tell GLUT to call update again in 25 milliseconds
	glutTimerFunc(25, update, 0);
}

int main(int argc, char** argv) {

	BoxBuilder builder;
	Mesh m;
	
	MeshFactory::Build(&m, builder);
	go.AddComponent(&m);
	go.transform.Move(Vector3f(0.0f, 0.0f, -5.0f));
	//go.transform.Rotate(Vector3f(0.0f, 45.0f, 30.0f));
	//m.Print();

	Mesh2D mesh2d(0,1024,0,600);
	guigo.AddComponent(&mesh2d);
	guigo.transform.Move(Vector3f(0.0f, 0.0f, -5.0f));

	//Initialize GLUT
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(1024, 600); //Set the window size
	
	//Create the window
	glutCreateWindow("Basic Shapes - videotutorialsrock.com");
	initRendering(); //Initialize rendering
	
	//Set handler functions for drawing, keypresses, and window resizes
	glutDisplayFunc(drawScene);
	glutKeyboardFunc(handleKeypress);
	glutReshapeFunc(handleResize);
	
	glutTimerFunc(25, update, 0); //Add a timer
	
	glutMainLoop(); //Start the main loop.  glutMainLoop doesn't return.
	return 0; //This line is never reached
}









