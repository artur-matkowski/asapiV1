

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
	
	GameObject* RefBG = new GameObject("RefBG");
	RefBG->AddComponent(new TexturedMaterial("assets/REF.png"));

	OGLESYSTEMS::pushNodeTo2DHierarchy(RefBG);
	
}


GameObject* SetupGlassPanel(int posX, int posY)
{
	GameObject* GlassPanelGO = new GameObject("GlassPanel");
	GlassPanelGO->AddComponent(new TexturedMaterial("assets/GlassPanelAndSliderBG.png"));

	GlassPanelGO->GetTransformation().Move2DTo(Vector2f(posX, posY));

	return GlassPanelGO;
}



int main(int argc, char** argv) {

	OGLESYSTEMS::init(argc, argv, 1024, 600, "OGLE by Artur Matkowski");

	SetupRefBackground();


	//OGLESYSTEMS::pushNodeTo2DHierarchy(SetupGlassPanel(16, 16));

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

/*
	GameObject* materialTestGo = new GameObject("MaterialGO");
	materialTestGo->AddComponent(new TexturedMaterial("assets/GlassPanelAndSliderBG.png"));
	OGLESYSTEMS::pushNodeTo2DHierarchy(materialTestGo);
*/


	GameObject* materialTestGo = new GameObject("ShaderGO");
	materialTestGo->AddComponent(new TextureBlendMaterial("assets/toggleA.png", "assets/toggleB.png"));
	OGLESYSTEMS::pushNodeTo2DHierarchy(materialTestGo);

	OGLESYSTEMS::EventSystem.registerEvent(KEYBORDEVENT, OnKeyboardDown, 0x0);


	OGLESYSTEMS::start(60);

	return 0;
}









