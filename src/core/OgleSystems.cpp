#include "OgleSystems.hpp"
#include <execinfo.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>

#include "Log.hpp"

void segmentatinFoultHendler(int sig) {

	int j, nptrs;
#define SIZE 128
	void *buffer[SIZE];
	char **strings;
	std::string buff;

	nptrs = backtrace(buffer, SIZE);

	buff = string("SEGMENTATION FOULT: backtrace() returned ") + std::to_string(nptrs) + string(" addresses\n");


	strings = backtrace_symbols(buffer, nptrs);
	if (strings == NULL) {
	    buff += string("no backtrace_symbols");
	    exit(EXIT_FAILURE);
	}

	for (j = 0; j < nptrs; j++)
	    buff += string("\t") + string(strings[j]) + string("\n");

	Debug::Trace(DebugLevel::ERROR) << buff << std::endl;

	free(strings);
  	exit(1);
}


//Initializes 3D rendering
void OGLESYSTEMS::initRendering() {
	//Makes 3D drawing work when something is in front of something else
	glDisable(GL_DEPTH_TEST);
	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_NORMALIZE);
	glEnable(GL_COLOR_MATERIAL);

}


void OGLESYSTEMS::drawScene() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glPolygonMode( GL_FRONT_AND_BACK, GL_FILL );

	//glEnable(GL_DEPTH_TEST);

	//OGLESYSTEMS::getobj().renderer->Render3D(OGLESYSTEMS::getobj().root3D);

	//glDisable(GL_DEPTH_TEST);
	OGLESYSTEMS::getobj().renderer->Render2D(OGLESYSTEMS::getobj().root2D);

	glutSwapBuffers(); //Send the 3D scene to the screen
}

int getFreeVideoMemory()
{
	int availableKB[4];
#ifdef GL234
	if(GLEW_NVX_gpu_memory_info)
		glGetIntegerv(GL_GPU_MEMORY_INFO_CURRENT_AVAILABLE_VIDMEM_NVX,&availableKB[0]);
	int temp=GLEW_ATI_meminfo;
	if(GLEW_ATI_meminfo)
		glGetIntegerv(GL_TEXTURE_FREE_MEMORY_ATI,availableKB);
	return availableKB[0];
#endif
	return 0;
}

void OGLESYSTEMS::onAwake(int value) {

	//glutPostRedisplay(); 
    //OGLESYSTEMS::getobj().root3D.OnAwake();
    //OGLESYSTEMS::getobj().root2D.OnAwake();
	//OGLESYSTEMS::DebugInfo.OnAwake();
	
	//OGLESYSTEMS::update(value);
}

void OGLESYSTEMS::update(int value) {

    auto newTimeStamp = std::chrono::system_clock::now();
    std::chrono::duration<double> deltaTime = newTimeStamp - OGLESYSTEMS::getobj().timeStamp;
    OGLESYSTEMS::getobj().timeStamp = newTimeStamp;

    float dTime = deltaTime.count();

	//OGLESYSTEMS::DebugInfo.update(dTime);

	//OGLESYSTEMS::getobj().root2D.Update(dTime);

	int size = OGLESYSTEMS::UpdatableComponents.size();
	for(int i=0; i<size; ++i)
	{
		OGLESYSTEMS::UpdatableComponents[i]->Update(dTime);
	}

	size = OGLESYSTEMS::AwakableComponents.size();
	for(int i=0; i<size; ++i)
	{
		OGLESYSTEMS::AwakableComponents[i]->OnAwakeInternal(0.0f);
	}
	OGLESYSTEMS::AwakableComponents.clear();

	glutPostRedisplay(); 
	glutTimerFunc(value, update, value);

	FRAMEMS(dTime);
    COMPILEPROFILEDATA(OGLESYSTEMS::getobj().IP, OGLESYSTEMS::getobj().port);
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
	OGLESYSTEMS::EventSystem.Invoke(KEYBORDEVENT, &data);
}

void handleSpecialKeypress(int key, int x, int y)
{
	KeyboardEventData data(key,x,y);
	OGLESYSTEMS::EventSystem.Invoke(KEYBORDSPECIALEVENT, &data);
}

void mouseClicks(int button, int state, int x, int y)
{
	MouseEventData data(button, state, x, y);
	OGLESYSTEMS::EventSystem.Invoke(MOUSEEVENT, &data);
}

void mousePassiveMove(int x, int y)
{
	MouseMoutionData data(x, y);
	OGLESYSTEMS::EventSystem.Invoke(MOUSEMOVEMENTPASSIVE, &data);

	//LOG_DEBUG("mouse passive move", 0);
}

void mouseDragMove(int x, int y)
{
	MouseMoutionData data(x, y);
	OGLESYSTEMS::EventSystem.Invoke(MOUSEMOVEMENTACTIVE, &data);

	//LOG_DEBUG("mouse drag move", 0);
}

Renderer* OGLESYSTEMS::getRenderer()
{
	return getobj().renderer;
}



EventMap<int> OGLESYSTEMS::EventSystem;
vector<ComponentBase*> OGLESYSTEMS::UpdatableComponents;
vector<ComponentBase*> OGLESYSTEMS::AwakableComponents;

ResourceManagerSystem OGLESYSTEMS::resourceManagerSystem;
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

void OGLESYSTEMS::init(int argc, char ** argv, int width, int height, const char* windowName, const char* assetFolderPath)
{
  	signal(SIGSEGV, segmentatinFoultHendler);

	glutInit(&argc, argv);

	std::string msg = "Invoke Params:\n";
	for(int i=0; i<argc; ++i)
	{
		msg += "\t" + string(argv[i]);
	}

	Debug::Trace(DebugLevel::INFO) << msg << std::endl;


	char* buff = 0;
	char result[1024] = {0};

	ssize_t count = readlink("/proc/self/exe", result, 1024);
	if (count != -1)
	{
		buff = dirname(result);
	}

	OGLESYSTEMS::getobj().pathToExeFolder = string(buff);
	OGLESYSTEMS::getobj().pathToAssetFolder = assetFolderPath==0 ? string(buff) : string(assetFolderPath);


	Debug::Trace << "App home folder: " << OGLESYSTEMS::getobj().pathToExeFolder << std::endl;


	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(width, height); //Set the window size
	//glutGameModeString( "1024x600:32" ); //the settings for fullscreen mode
	//glutEnterGameMode();
	
	//Create the window
	glutCreateWindow(windowName);


	//Set handler functions for drawing, keypresses, and window resizes
	OGLESYSTEMS::initRendering();
	
	glutDisplayFunc(drawScene);
	glutKeyboardFunc(handleKeypress);
	glutSpecialFunc(handleSpecialKeypress);
	glutReshapeFunc(handleResize);
	glutMouseFunc(mouseClicks);
	glutMotionFunc(mouseDragMove);
	glutPassiveMotionFunc(mousePassiveMove);

	glClearColor(0.0, 0.0, 1.0, 0.0);


	Debug::Trace << "OGLE init" << std::endl;
	
	OGLESYSTEMS::getobj().renderer = new Renderer(width , height);

	//glewExperimental = GL_TRUE ;

	GLenum err = glewInit();

	if (err != GLEW_OK)
	{
		Debug::Trace(DebugLevel::ERROR) << "Can't initialize GLEW" << std::endl;
		exit(1); 
	}
	if (!GLEW_VERSION_2_1) 
	{
		Debug::Trace(DebugLevel::ERROR) << "No support for GLEW 2.1 API" << std::endl;
	}

	Debug::Trace(DebugLevel::INFO) << "GL initialized with version: " << glGetString(GL_VERSION) << std::endl;

}
void OGLESYSTEMS::pushNodeTo2DHierarchy(GameObject* go)
{
	OGLESYSTEMS::getobj().root2D.AddChild(go);
}
void OGLESYSTEMS::pushNodeTo3DHierarchy(GameObject* go)
{
	OGLESYSTEMS::getobj().root3D.AddChild(go);
}


void OGLESYSTEMS::start(float fpsLimiter)
{
	int miliseconds = 1000.0 / fpsLimiter;


    OGLESYSTEMS::getobj().timeStamp = std::chrono::system_clock::now();

	glutTimerFunc(miliseconds, OGLESYSTEMS::update, miliseconds); //Add a timer

	glutMainLoop(); //Start the main loop.  glutMainLoop doesn't return.
}

string OGLESYSTEMS::getPathToExeFolder()
{
	return OGLESYSTEMS::getobj().pathToExeFolder;
}

string OGLESYSTEMS::getPathToAssetFolder()
{
	return OGLESYSTEMS::getobj().pathToAssetFolder;
}

void OGLESYSTEMS::ProvideProfilingOptions(const char* IP, const int port)
{
	OGLESYSTEMS::getobj().port = port;
	strncpy(OGLESYSTEMS::getobj().IP, IP, sizeof(OGLESYSTEMS::getobj().IP) - 1);
	OGLESYSTEMS::getobj().IP[sizeof(OGLESYSTEMS::getobj().IP) - 1] = '\0';
}