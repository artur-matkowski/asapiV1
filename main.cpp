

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
	
	GameObject* RefBG = new GameObject("background");
	RefBG->AddComponent(new TexturedMaterial("assets/background.png"));
	//RefBG->AddComponent(new TexturedMaterial("assets/REF.png"));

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
	Text* textMat;

/*
	GameObject* GaugeRoot = new GameObject("GaugeRoot");
	GaugeRoot->AddComponent(new Gauge());
	GaugeRoot->GetTransformation().Move2DBy(Vector2f(800.0f, 300.0f));

	OGLESYSTEMS::pushNodeTo2DHierarchy(GaugeRoot);
*/
///////////////////////////
	
	GameObject* TogglePodajnikZasobnika = new GameObject("TogglePodajnikZasobnika");
	TogglePodajnikZasobnika->AddComponent(new Toggle());
	TogglePodajnikZasobnika->GetTransformation().Move2DBy(Vector2f(225.0f, 89.0f));
	//TogglePodajnikZasobnika->GetTransformation().Rotate2DBy(89.0f);
	OGLESYSTEMS::pushNodeTo2DHierarchy(TogglePodajnikZasobnika);


	GameObject* TextPodajnikZasobnika = new GameObject("TextPodajnikZasobnika");
	TextPodajnikZasobnika->GetTransformation().Move2DBy(Vector2f(225.0f, 89.0f));
	textMat = new Text();
	textMat->setFont("assets/ubuntu/Ubuntu-C.ttf", 14);
	textMat->setOffset(Vector2f(-128.0, -16.0f));
	textMat->setText_ThSafe("Podajnik\nZasobnika");
	TextPodajnikZasobnika->AddComponent(textMat);
	OGLESYSTEMS::pushNodeTo2DHierarchy(TextPodajnikZasobnika);

///////////////////////////
	
	GameObject* TogglePodajnikPieca = new GameObject("TogglePodajnikPieca");
	TogglePodajnikPieca->AddComponent(new Toggle());
	TogglePodajnikPieca->GetTransformation().Move2DBy(Vector2f(225.0f, 149.0f));
	OGLESYSTEMS::pushNodeTo2DHierarchy(TogglePodajnikPieca);

	GameObject* TextPodajnikPieca = new GameObject("TextPodajnikPieca");
	TextPodajnikPieca->GetTransformation().Move2DBy(Vector2f(225.0f, 149.0f));
	textMat = new Text();
	textMat->setFont("assets/ubuntu/Ubuntu-C.ttf", 14);
	textMat->setOffset(Vector2f(-128.0, -16.0f));
	textMat->setText_ThSafe("Podajnik\nPieca");
	TextPodajnikPieca->AddComponent(textMat);
	OGLESYSTEMS::pushNodeTo2DHierarchy(TextPodajnikPieca);


///////////////////////////
	
	GameObject* ToggleZapalarka = new GameObject("ToggleZapalarka");
	ToggleZapalarka->AddComponent(new Toggle());
	ToggleZapalarka->GetTransformation().Move2DBy(Vector2f(225.0f, 209.0f));
	OGLESYSTEMS::pushNodeTo2DHierarchy(ToggleZapalarka);

	GameObject* TextZapalarka = new GameObject("TextZapalarka");
	TextZapalarka->GetTransformation().Move2DBy(Vector2f(225.0f, 209.0f));
	textMat = new Text();
	textMat->setFont("assets/ubuntu/Ubuntu-C.ttf", 14);
	textMat->setOffset(Vector2f(-128.0, -8.0f));
	textMat->setText_ThSafe("j J Zapalarka");
	TextZapalarka->AddComponent(textMat);
	OGLESYSTEMS::pushNodeTo2DHierarchy(TextZapalarka);


///////////////////////////
	
	GameObject* TogglePompaCO = new GameObject("TogglePompaCO");
	TogglePompaCO->AddComponent(new Toggle());
	TogglePompaCO->GetTransformation().Move2DBy(Vector2f(225.0f, 269.0f));
	OGLESYSTEMS::pushNodeTo2DHierarchy(TogglePompaCO);

	GameObject* TextPompaCO = new GameObject("TextPompaCO");
	TextPompaCO->GetTransformation().Move2DBy(Vector2f(225.0f, 269.0f));
	textMat = new Text();
	textMat->setFont("assets/ubuntu/Ubuntu-C.ttf", 14);
	textMat->setOffset(Vector2f(-128.0, -8.0f));
	textMat->setText_ThSafe("Pompa c.o.");
	TextPompaCO->AddComponent(textMat);
	OGLESYSTEMS::pushNodeTo2DHierarchy(TextPompaCO);



	GameObject* SliderRuszt = new GameObject("SliderRuszt");
	SliderRuszt->AddComponent(new Slider(Vector2f(180.0, 0.0)));
	SliderRuszt->GetTransformation().Move2DBy(Vector2f(100.0f, 369.0f));
	OGLESYSTEMS::pushNodeTo2DHierarchy(SliderRuszt);


	GameObject* Sliders = new GameObject("Sliders");
	Sliders->AddComponent(new Slider(Vector2f(180.0, 0.0)));
	Sliders->GetTransformation().Move2DBy(Vector2f(100.0f, 449.0f));
	OGLESYSTEMS::pushNodeTo2DHierarchy(Sliders);

	GameObject* TextRuszt = new GameObject("TextRuszt");
	TextRuszt->GetTransformation().Move2DBy(Vector2f(100.0f, 339.0f));
	textMat = new Text();
	textMat->setFont("assets/ubuntu/Ubuntu-C.ttf", 14);
	textMat->setText_ThSafe("Ruszt");
	TextRuszt->AddComponent(textMat);
	OGLESYSTEMS::pushNodeTo2DHierarchy(TextRuszt);

	GameObject* TextWentylator = new GameObject("TextWentylator");
	TextWentylator->GetTransformation().Move2DBy(Vector2f(100.0f, 419.0f));
	textMat = new Text();
	textMat->setFont("assets/ubuntu/Ubuntu-C.ttf", 14);
	textMat->setText_ThSafe("Wentylator");
	TextWentylator->AddComponent(textMat);
	OGLESYSTEMS::pushNodeTo2DHierarchy(TextWentylator);

	GameObject* TempCO = new GameObject("TempCO");
	TempCO->GetTransformation().Move2DBy(Vector2f(480.0f, 226.0f));
	textMat = new Text();
	textMat->setFont("assets/ubuntu/Ubuntu-C.ttf", 20);
	textMat->setText_ThSafe("68C");
	TempCO->AddComponent(textMat);
	OGLESYSTEMS::pushNodeTo2DHierarchy(TempCO);



	GameObject* TempPow = new GameObject("TempPow");
	TempPow->GetTransformation().Move2DBy(Vector2f(470.0f, 386.0f));
	textMat = new Text();
	textMat->setFont("assets/ubuntu/Ubuntu-C.ttf", 20);
	textMat->setText_ThSafe("68C");
	TempPow->AddComponent(textMat);
	OGLESYSTEMS::pushNodeTo2DHierarchy(TempPow);



	GameObject* TempPieca = new GameObject("TempPieca");
	TempPieca->GetTransformation().Move2DBy(Vector2f(600.0f, 386.0f));
	textMat = new Text();
	textMat->setFont("assets/ubuntu/Ubuntu-C.ttf", 20);
	textMat->setText_ThSafe("68C");
	TempPieca->AddComponent(textMat);
	OGLESYSTEMS::pushNodeTo2DHierarchy(TempPieca);




	GameObject* SlimakPodajnika = new GameObject("SlimakPodajnika");
	SlimakPodajnika->AddComponent(new Slimak(0.2));
	SlimakPodajnika->GetTransformation().Move2DBy(Vector2f(780.0f, 270.0f));
	OGLESYSTEMS::pushNodeTo2DHierarchy(SlimakPodajnika);





	GameObject* SlimakPieca = new GameObject("SlimakPieca");
	SlimakPieca->AddComponent(new Slimak(-0.2));
	SlimakPieca->GetTransformation().Move2DBy(Vector2f(780.0f, 350.0f));
	OGLESYSTEMS::pushNodeTo2DHierarchy(SlimakPieca);


	GameObject* FlameGO = new GameObject("FlameGO");
	FlameGO->AddComponent(new Flame());
	//FlameGO->GetTransformation().Move2DBy(Vector2f(640.0f, 360.0f));
	FlameGO->GetTransformation().Move2DBy(Vector2f(800.0f, 360.0f));
	OGLESYSTEMS::pushNodeTo2DHierarchy(FlameGO);



/*
	GameObject* materialTestGo = new GameObject("ShaderGO");
	materialTestGo->AddComponent(new TextureBlendMaterial("assets/toggleA.png", "assets/toggleB.png"));
	OGLESYSTEMS::pushNodeTo2DHierarchy(materialTestGo);
*/
	OGLESYSTEMS::EventSystem.registerEvent(KEYBORDEVENT, OnKeyboardDown, 0x0);


	OGLESYSTEMS::start(30);

	return 0;
}









