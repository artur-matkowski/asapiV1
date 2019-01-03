/*
 * GL01Hello.cpp: Test OpenGL/GLUT C/C++ Setup
 * Tested under Eclipse CDT with MinGW/Cygwin and CodeBlocks with MinGW
 * To compile with -lfreeglut -lglu32 -lopengl32
 */

#include <GL/glut.h>  // GLUT, include glu.h and gl.h
#include <stdlib.h>
#include <stdio.h>
#include <png.h>
#include <iostream>
#include <cstring>
#include "ImageBuilder.hpp"
 

using namespace std;

Image *img, *img2;

void init(void) {
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glEnable(GL_DEPTH_TEST);
    // The following two lines enable semi transparent
    glEnable(GL_BLEND);
    glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
 
    bool hasAlpha;

    ImageConstructor* imgConstructor = new pngConstructor("logo.png");
    img = new Image(ImageBuilder::BuildImage(imgConstructor));
    delete imgConstructor;
    imgConstructor = new pngConstructor("logo2.png");
    img2 = new Image(ImageBuilder::BuildImage(imgConstructor));
    delete imgConstructor;

    if (!img->LoadedOk()) {
        std::cout << "Unable to load png file" << std::endl;
        return;
    }
    img->PrepareTexture();
    img2->PrepareTexture();
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    //glEnable(GL_TEXTURE_2D);
    glShadeModel(GL_FLAT);
}

/* Handler for window-repaint event. Call back when the window first appears and
   whenever the window needs to be re-painted. */
int counter = 0;
void display() {
   glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Set background color to black and opaque
   glClear(GL_COLOR_BUFFER_BIT);         // Clear the color buffer (background)
 glEnable(GL_TEXTURE_2D);
 	//if(counter++ % 2 == 1)
 		//img->BindTexture();
 	//else
 	//	img2->BindTexture();

   // Draw a Red 1x1 Square centered at origin
   glBegin(GL_QUADS);              // Each set of 4 vertices form a quad
      //glColor3f(1.0f, 0.0f, 0.0f); // Red
      glTexCoord2f(0.0, 0.0);
      glVertex2f(-0.5f, -0.5f);    // x, y
      glTexCoord2f(0.0, 1.0);
      glVertex2f( 0.5f, -0.5f);
      glTexCoord2f(1.0, 1.0);
      glVertex2f( 0.5f,  0.5f);
      glTexCoord2f(1.0, 0.0);
      glVertex2f(-0.5f,  0.5f);
   glEnd();

    glDisable(GL_TEXTURE_2D);

    glutSwapBuffers();
    printf("%d\n", counter);
}

void update(int value) {

	glutPostRedisplay(); //Tell GLUT that the display has changed
	
	//Tell GLUT to call update again in 25 milliseconds
	glutTimerFunc(25, update, 0);
}

/* Main function: GLUT runs as a console application starting at main()  */
int main(int argc, char** argv) {
   glutInit(&argc, argv); 
   glutInitWindowSize(1024, 600);   // Set the window's initial width & height
   glutInitWindowPosition(500, 700); // Position the window's initial top-left corner
   glutCreateWindow("OpenGL Setup Test"); // Create a window with the given title
   glutDisplayFunc(display); // Register display callback handler for window re-paint
   init();                // Initialize GLUT
	glutTimerFunc(25, update, 0); //Add a timer
   glutMainLoop();           // Enter the event-processing loop

   delete img;
   delete img2;

   return 0;
}