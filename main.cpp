

#include "../C-Logger/inc/LOG.hpp"

#include <iostream>
#include <stdlib.h> //Needed for "exit" function
#include <unistd.h>
#include <libgen.h>

#include "OGLE.hpp"

using namespace std;



void OnKeyboardDown(OGLESYSTEMS::EVENT::EVENTDATABASE * _data, void* _pointer)
{
	KeyboardEventData * data = (KeyboardEventData*)_data;

	if(data->key == 27)
	{
		exit(0);
	}

}

void SetupRefBackground()
{
	FlatMesh flatBuilder(1024, 600);
	Mesh* mesh = new Mesh;
	MeshFactory::Build(mesh, flatBuilder);

	GameObject* RefBG = new GameObject("RefBG");
	RefBG->AddComponent(mesh);

	RefBG->color = Vector3f(1.0, 1.0, 1.0);

	Texture* tex;

	tex = new Texture("assets/REF.png");
	RefBG->AddComponent(tex);
	if(! tex->GetTexture().LoadedOk())
	{
		fprintf(stderr, "\nTexture loading error: %s", "assets/REF.png");
		fflush(stderr);
	}
	tex->GetTexture().PrepareTexture();

	OGLESYSTEMS::pushNodeTo2DHierarchy(RefBG);
}


GameObject* SetupImage(int posX, int posY, int width, int height,const string & name,const string & filename)
{
	FlatMesh flatBuilder(width, height);
	Mesh* mesh = new Mesh;
	MeshFactory::Build(mesh, flatBuilder);
	string path = "assets/" + filename;

	GameObject* ImageGo = new GameObject(name);
	ImageGo->AddComponent(mesh);

	ImageGo->color = Vector3f(1.0, 1.0, 1.0);

	Texture* tex;

	tex = new Texture(path);
	ImageGo->AddComponent(tex);
	if(! tex->GetTexture().LoadedOk())
	{
		
		fprintf(stderr, "\nTexture loading error: %s", path);
		fflush(stderr);
	}
	tex->GetTexture().PrepareTexture();

	ImageGo->GetTransformation().Move2DTo(Vector2f(posX, posY));

	return ImageGo;
}

GameObject* SetupGlassPanel(int posX, int posY)
{
	FlatMesh flatBuilder(300, 100);
	Mesh* mesh = new Mesh;
	MeshFactory::Build(mesh, flatBuilder);

	GameObject* GlassPanelGO = new GameObject("GlassPanel");
	GlassPanelGO->AddComponent(mesh);

	GlassPanelGO->color = Vector3f(1.0, 1.0, 1.0);

	Texture* tex;

	tex = new Texture("assets/GlassPanelAndSliderBG.png");
	GlassPanelGO->AddComponent(tex);
	if(! tex->GetTexture().LoadedOk())
	{
		fprintf(stderr, "\nTexture loading error: %s", "assets/GlassPanelAndSliderBG.png");
		fflush(stderr);
	}
	tex->GetTexture().PrepareTexture();

	GlassPanelGO->GetTransformation().Move2DTo(Vector2f(posX, posY));

	return GlassPanelGO;
}

GameObject* SetupFanPanel(int posX, int posY)
{
	SetupGlassPanel(0,0);
	GameObject* glassPanel = SetupImage(0, 0, 300, 100, "GlassPanel", "GlassPanelAndSliderBG.png");
}


int main(int argc, char** argv) {

	OGLESYSTEMS::init(argc, argv, 1024, 600, "OGLE by Artur Matkowski");

	SetupRefBackground();


	OGLESYSTEMS::pushNodeTo2DHierarchy(SetupGlassPanel(16, 16));

	GameObject* GaugeRoot = new GameObject("GaugeRoot");
	GaugeRoot->AddComponent(new Gauge());
	GaugeRoot->GetTransformation().Move2DBy(Vector2f(800.0f, 300.0f));

	OGLESYSTEMS::pushNodeTo2DHierarchy(GaugeRoot);


	GameObject* ToggleRoot = new GameObject("ToggleRoot");
	ToggleRoot->AddComponent(new Toggle());
	//ToggleRoot->AddComponent(new CircleColider(Vector3f(64.0, 32.0, 0.0), 30));
	ToggleRoot->AddComponent(new BoxColider(Vector3f(0.0, 32.0, 0.0), Vector3f(128.0, 32.0, 0.0), 30));
	ToggleRoot->GetTransformation().Move2DBy(Vector2f(0.0f, 128.0f));

	GameObject* ToggleRoot2 = new GameObject("ToggleRoot2");
	ToggleRoot2->AddChild(ToggleRoot);
	//ToggleRoot2->GetTransformation().Rotate2DBy(30.0f);

	OGLESYSTEMS::pushNodeTo2DHierarchy(ToggleRoot2);


	GameObject* materialTestGo = new GameObject("MaterialGO");
	materialTestGo->AddComponent(new TexturedMaterial("assets/GlassPanelAndSliderBG.png"));

	OGLESYSTEMS::pushNodeTo2DHierarchy(materialTestGo);


	OGLESYSTEMS::EventSystem.registerEvent(KEYBORDEVENT, OnKeyboardDown, 0x0);


	OGLESYSTEMS::start(25);

	return 0;
}









