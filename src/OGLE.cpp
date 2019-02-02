#include "OGLE.hpp"

#include "../../C-Logger/inc/LOG.hpp"

//Initializes 3D rendering
void OGLESYSTEMS::initRendering() {
	//Makes 3D drawing work when something is in front of something else
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_NORMALIZE);
	glEnable(GL_COLOR_MATERIAL);

}



void OGLESYSTEMS::drawScene() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glPolygonMode( GL_FRONT_AND_BACK, GL_FILL );

	glEnable(GL_DEPTH_TEST);

	OGLESYSTEMS::getobj().renderer->Render3D(OGLESYSTEMS::getobj().root3D);

	glDisable(GL_DEPTH_TEST);
	OGLESYSTEMS::getobj().renderer->Render2D(OGLESYSTEMS::getobj().root2D);

//glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);	// Clear Screen And Depth Buffer

	glPushMatrix();
	glLoadIdentity();					// Reset The Current Modelview Matrix
	glTranslatef(0.0f,0.0f,-1.0f);				// Move One Unit Into The Screen

	// Blue Text
	glColor3ub(0,0,0xff);

	// Position The WGL Text On The Screen
	glRasterPos2f(-0.40f, 0.35f);

	// Here We Print Some Text Using Our FreeType Font
	// The only really important command is the actual print() call,
	// but for the sake of making the results a bit more interesting
	// I have put in some code to rotate and scale the text.

	// Red text
	glColor3ub(0xff,0,0);

	//glPushMatrix();
	glLoadIdentity();
	//glRotatef(cnt1,0,0,1);
	glScalef(1,1,1);
	glTranslatef(-180,0,0);
	freetype::print(OGLESYSTEMS::getobj().our_font, 320, 240, "Active FreeType Text - %.2f", 4.34);
	glPopMatrix();

	glutSwapBuffers(); //Send the 3D scene to the screen
}

void OGLESYSTEMS::update(int value) {
	glutPostRedisplay(); //Tell GLUT that the display has changed
	
	//Tell GLUT to call update again in 25 milliseconds


    auto newTimeStamp = std::chrono::system_clock::now();
    std::chrono::duration<double> deltaTime = newTimeStamp - OGLESYSTEMS::getobj().timeStamp;
    OGLESYSTEMS::getobj().timeStamp = newTimeStamp;

	OGLESYSTEMS::getobj().root2D.Update(deltaTime.count());

	glutTimerFunc(25, update, 0);
}

//Called when the window is resized
void handleResize(int w, int h) {
	//Tell OpenGL how to convert from coordinates to pixel values
	glViewport(0, 0, w, h);
	
	glMatrixMode(GL_PROJECTION); //Switch to setting the camera perspective
	
	//Set the camera perspective
	glLoadIdentity(); //Reset the camera

	gluPerspective(45.0,                  //The camera angle
				   (double)w / (double)h, //The width-to-height ratio
				   1.0,                   //The near z clipping coordinate
				   200.0);  


	OGLESYSTEMS::getRenderer()->setResolution(w, h);
}

void handleKeypress(unsigned char key, int x, int y)
{
	KeyboardEventData data(key,x,y);
	OGLESYSTEMS::EventSystem.invokeEvent(KEYBORDEVENT, &data);
}

void mouseClicks(int button, int state, int x, int y)
{
	MouseEventData data(button, state, x, y);
	OGLESYSTEMS::EventSystem.invokeEvent(MOUSEEVENT, &data);
}

void mousePassiveMove(int x, int y)
{
	MouseMoutionData data(x, y);
	OGLESYSTEMS::EventSystem.invokeEvent(MOUSEMOVEMENTPASSIVE, &data);

	//LOG_DEBUG("mouse passive move", 0);
}

void mouseDragMove(int x, int y)
{
	MouseMoutionData data(x, y);
	OGLESYSTEMS::EventSystem.invokeEvent(MOUSEMOVEMENTACTIVE, &data);

	//LOG_DEBUG("mouse drag move", 0);
}

Renderer* OGLESYSTEMS::getRenderer()
{
	return getobj().renderer;
}

void OGLESYSTEMS::EVENT::registerEvent(eEventType et, eventFunc ef, void* target)
{
	eventMap[et].push_back(pair<eventFunc, void*>(ef, target));
}

void OGLESYSTEMS::EVENT::invokeEvent(eEventType e, EVENTDATABASE * data)
{
	for(int i=0; i<eventMap[e].size(); ++i)
	{
		eventMap[e][i].first(data, eventMap[e][i].second);
	}
}



OGLESYSTEMS::EVENT OGLESYSTEMS::EventSystem;
OGLESYSTEMS::OGLESYSTEMS()
	:root3D("root3D")
	,root2D("root2D")
{
}




OGLESYSTEMS& OGLESYSTEMS::getobj()
{
	static OGLESYSTEMS* obj = 0;
	if(obj==0)
	{
		obj = new OGLESYSTEMS();
	}
	return *obj;
}

void OGLESYSTEMS::init(int argc, char ** argv, int width, int height, const char* windowName)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(width, height); //Set the window size
	
	//Create the window
	glutCreateWindow(windowName);


	//Set handler functions for drawing, keypresses, and window resizes
	OGLESYSTEMS::initRendering();
	
	glutDisplayFunc(drawScene);
	glutKeyboardFunc(handleKeypress);
	glutReshapeFunc(handleResize);
	glutMouseFunc(mouseClicks);
	glutMotionFunc(mouseDragMove);
	glutPassiveMotionFunc(mousePassiveMove);

	LOG_DEBUG("OGLE init", 0);
	
	OGLESYSTEMS::getobj().renderer = new Renderer(width , height);

    OGLESYSTEMS::getobj().our_font.init("Test.ttf", 16);
}
void OGLESYSTEMS::pushNodeTo2DHierarchy(GameObject* go)
{
	OGLESYSTEMS::getobj().root2D.AddChild(go);
}
void OGLESYSTEMS::pushNodeTo3DHierarchy(GameObject* go)
{
	OGLESYSTEMS::getobj().root3D.AddChild(go);
}


void OGLESYSTEMS::start(int miliseconds)
{
    OGLESYSTEMS::getobj().root3D.Init();
    OGLESYSTEMS::getobj().root2D.Init();

    OGLESYSTEMS::getobj().timeStamp = std::chrono::system_clock::now();

	glutTimerFunc(miliseconds, OGLESYSTEMS::update, 0); //Add a timer
	
	glutMainLoop(); //Start the main loop.  glutMainLoop doesn't return.
}
