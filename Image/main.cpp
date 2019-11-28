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
#include "ImageDataBuilder.hpp"
#include "LOG.hpp"
 

using namespace std;

ImageData *img;
uint textureID = -1;

void handleKeypress(unsigned char key, int x, int y) {
	switch (key) {
		case 27: //Escape key
			exit(0);
	}
}

void initRendering() {
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_NORMALIZE);
	glEnable(GL_COLOR_MATERIAL);


    //ImageDataConstructor* imgConstructor = new pngConstructor("logo.png");
    //ImageDataConstructor* imgConstructor = new pngConstructor("logo2.png");
    //ImageDataConstructor* imgConstructor = new jpgConstructor("plik.jpeg");
    ImageDataConstructor* imgConstructor = new jpgConstructor("website.jpg");
    img = new ImageData(ImageDataBuilder::BuildImageData(imgConstructor));


	glGenTextures(1, &textureID);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glBindTexture(GL_TEXTURE_2D, textureID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, img->GetWidth(),
             img->GetHeight(), 0, GL_RGBA, GL_UNSIGNED_BYTE,
             img->GetData());


    delete imgConstructor;
}

void handleResize(int w, int h) {
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(45.0, (float)w / (float)h, 1.0, 200.0);
}


void drawScene() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	
	glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
	
	glTranslatef(0.0f, 0.0f, -10.0f);
	
	GLfloat ambientLight[] = {0.2f, 0.2f, 0.2f, 1.0f};
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambientLight);
	
	GLfloat directedLight[] = {0.7f, 0.7f, 0.7f, 1.0f};
	GLfloat directedLightPos[] = {-10.0f, 15.0f, 20.0f, 0.0f};
	glLightfv(GL_LIGHT0, GL_DIFFUSE, directedLight);
	glLightfv(GL_LIGHT0, GL_POSITION, directedLightPos);
	
	glEnable(GL_TEXTURE_2D);
	
	glBindTexture(GL_TEXTURE_2D, textureID);


	
	//Bottom
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glColor3f(1.0f, 1.0f, 1.0f);
	glBegin(GL_QUADS);
	
	//glNormal3f(0.0, 1.0f, 0.0f);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-2.5f, -2.5f, 0.0f);

	glTexCoord2f(1.0f, 0.0f);
	glVertex3f(2.5f, -2.5f, 0.0f);

	glTexCoord2f(1.0f, 1.0f);
	glVertex3f(2.5f, 2.5f, 0.0f);

	glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-2.5f, 2.5f, 0.0f);
	
	glEnd();
	
	glutSwapBuffers();
}


/* Main function: GLUT runs as a console application starting at main()  */
int main(int argc, char** argv) {


	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(1024, 600);
	
	glutCreateWindow("Textures - videotutorialsrock.com");
	initRendering();
	
	glutDisplayFunc(drawScene);
	glutKeyboardFunc(handleKeypress);
	glutReshapeFunc(handleResize);
	
	glutMainLoop();



   return 0;
}