#include "OGLE.hpp"


//Initializes 3D rendering
void OGLESYSTEMS::initRendering() {
	//Makes 3D drawing work when something is in front of something else
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_NORMALIZE);
	glEnable(GL_COLOR_MATERIAL);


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

	GameObject* toggle = new GameObject("GaugeRoot", &OGLESYSTEMS::getobj().root2D);
	toggle->AddComponent(new Gauge());

    OGLESYSTEMS::getobj().root3D.Init();
    OGLESYSTEMS::getobj().root2D.Init();
}



void OGLESYSTEMS::drawScene() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glPolygonMode( GL_FRONT_AND_BACK, GL_FILL );

	Renderer r(1024 , 600);
	glEnable(GL_DEPTH_TEST);

	r.Render3D(OGLESYSTEMS::getobj().root3D);

	glDisable(GL_DEPTH_TEST);
	r.Render2D(OGLESYSTEMS::getobj().root2D);

	glutSwapBuffers(); //Send the 3D scene to the screen
}

void OGLESYSTEMS::update(int value) {
	glutPostRedisplay(); //Tell GLUT that the display has changed
	
	//Tell GLUT to call update again in 25 milliseconds

	OGLESYSTEMS::getobj().root2D.Update();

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
				   (double)1024 / (double)600, //The width-to-height ratio
				   1.0,                   //The near z clipping coordinate
				   200.0);  
}

void handleKeypress(unsigned char key, int x, int y)
{
	KeyboardEventData data(key,x,y);
	OGLESYSTEMS::EventSystem.invokeEvent(KEYBORDEVENT, data);
}

void mouseClicks(int button, int state, int x, int y)
{
	MouseEventData data(button, state, x, y);
	OGLESYSTEMS::EventSystem.invokeEvent(MOUSEEVENT, data);
}


void OGLESYSTEMS::EVENT::registerEvent(eEventType et, eventFunc ef )
{
	eventMap[et].push_back(ef);
}

void OGLESYSTEMS::EVENT::invokeEvent(eEventType e, EVENTDATABASE & data)
{
	for(int i=0; i<eventMap[e].size(); ++i)
		eventMap[e][i](data);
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

void OGLESYSTEMS::init(int argc, char ** argv, int height, int width, const char* windowName)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(1024, 600); //Set the window size
	
	//Create the window
	glutCreateWindow("OGLE by Artur Matkowski");


	//Set handler functions for drawing, keypresses, and window resizes
	OGLESYSTEMS::initRendering();
	
	glutDisplayFunc(drawScene);
	glutKeyboardFunc(handleKeypress);
	glutReshapeFunc(handleResize);
	glutMouseFunc(mouseClicks);
	
}

void OGLESYSTEMS::start(int miliseconds)
{
	glutTimerFunc(miliseconds, OGLESYSTEMS::update, 0); //Add a timer
	
	glutMainLoop(); //Start the main loop.  glutMainLoop doesn't return.
}