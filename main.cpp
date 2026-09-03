#include <iostream>
#include <stdlib.h>
#include <unistd.h>
#include <libgen.h>


#include "SharedPtr.hpp"
#include "OGLE.hpp"

using namespace std;



void OnKeyboardDown(EVENTDATABASE * _data, void* _pointer)
{
	KeyboardEventData * data = (KeyboardEventData*)_data;

	if(data->key == 27)
	{
		exit(0);
	}

}


void SetupPeriferalMenu(GameObject* periferalMenu)
{
	Text* textMat;


	GameObject* buttonGradientA = new GameObject("buttonGradientA");
	TexturedShadedMaterial* buttonGradientAmat = new TexturedShadedMaterial("selectedGradient.png");
	buttonGradientA->AddComponent(buttonGradientAmat);
	periferalMenu->AddChild( buttonGradientA );

	GameObject* TogglePodajnikZasobnika = new GameObject("TogglePodajnikZasobnika");
	TogglePodajnikZasobnika->AddComponent(new Toggle());
	TogglePodajnikZasobnika->GetTransformation().Move2DBy(Vector2f(225.0f, 89.0f));
	//TogglePodajnikZasobnika->GetTransformation().Rotate2DBy(45.0f);
	periferalMenu->AddChild(TogglePodajnikZasobnika);


	GameObject* TextPodajnikZasobnika = new GameObject("TextPodajnikZasobnika");
	TextPodajnikZasobnika->GetTransformation().Move2DBy(Vector2f(225.0f, 89.0f));
	textMat = new Text();
	textMat->setFont("Lato-Regular.ttf", 14);
	textMat->setAlignment(AlignCenter);
	textMat->setOffset(Vector2f(-128.0, -16.0f));
	textMat->setText_ThSafe("Podajnik\nZasobnika");
	TextPodajnikZasobnika->AddComponent(textMat);
	periferalMenu->AddChild(TextPodajnikZasobnika);

///////////////////////////
	
	GameObject* TogglePodajnikPieca = new GameObject("TogglePodajnikPieca");
	TogglePodajnikPieca->AddComponent(new Toggle());
	TogglePodajnikPieca->GetTransformation().Move2DBy(Vector2f(225.0f, 149.0f));
	periferalMenu->AddChild(TogglePodajnikPieca);
	GameObject* TextPodajnikPieca = new GameObject("TextPodajnikPieca");
	TextPodajnikPieca->GetTransformation().Move2DBy(Vector2f(225.0f, 149.0f));
	textMat = new Text();
	textMat->setFont("Lato-Regular.ttf", 14);
	textMat->setOffset(Vector2f(-128.0, -16.0f));
	textMat->setText_ThSafe("Podajnik\nPieca");
	TextPodajnikPieca->AddComponent(textMat);
	periferalMenu->AddChild(TextPodajnikPieca);


///////////////////////////
	
	GameObject* ToggleZapalarka = new GameObject("ToggleZapalarka");
	ToggleZapalarka->AddComponent(new Toggle());
	ToggleZapalarka->GetTransformation().Move2DBy(Vector2f(225.0f, 209.0f));
	periferalMenu->AddChild(ToggleZapalarka);

	GameObject* TextZapalarka = new GameObject("TextZapalarka");
	TextZapalarka->GetTransformation().Move2DBy(Vector2f(225.0f, 209.0f));
	textMat = new Text();
	textMat->setFont("Lato-Regular.ttf", 14);
	textMat->setOffset(Vector2f(-128.0, -8.0f));
	textMat->setText_ThSafe("Zapalarka");
	TextZapalarka->AddComponent(textMat);
	periferalMenu->AddChild(TextZapalarka);


///////////////////////////
	
	GameObject* TogglePompaCO = new GameObject("TogglePompaCO");
	TogglePompaCO->AddComponent(new Toggle());
	TogglePompaCO->GetTransformation().Move2DBy(Vector2f(225.0f, 269.0f));
	periferalMenu->AddChild(TogglePompaCO);
	//OGLESYSTEMS::pushNodeTo2DHierarchy(TogglePompaCO);

	GameObject* TextPompaCO = new GameObject("TextPompaCO");
	TextPompaCO->GetTransformation().Move2DBy(Vector2f(225.0f, 269.0f));
	textMat = new Text();
	textMat->setFont("Lato-Regular.ttf", 14);
	textMat->setOffset(Vector2f(-128.0, -8.0f));
	textMat->setText_ThSafe("Pompa c.o.");
	TextPompaCO->AddComponent(textMat);
	periferalMenu->AddChild(TextPompaCO);



	GameObject* SliderRuszt = new GameObject("SliderRuszt");
	SliderRuszt->AddComponent(new Slider(Vector2f(180.0, 0.0)));
	SliderRuszt->GetTransformation().Move2DBy(Vector2f(100.0f, 369.0f));
	periferalMenu->AddChild(SliderRuszt);


	GameObject* Sliders = new GameObject("Sliders");
	Sliders->AddComponent(new Slider(Vector2f(180.0, 0.0)));
	Sliders->GetTransformation().Move2DBy(Vector2f(100.0f, 449.0f));
	periferalMenu->AddChild(Sliders);

	GameObject* TextRuszt = new GameObject("TextRuszt");
	TextRuszt->GetTransformation().Move2DBy(Vector2f(100.0f, 339.0f));
	textMat = new Text();
	textMat->setFont("Lato-Regular.ttf", 14);
	textMat->setText_ThSafe("Ruszt");
	TextRuszt->AddComponent(textMat);
	periferalMenu->AddChild(TextRuszt);

	GameObject* TextWentylator = new GameObject("TextWentylator");
	TextWentylator->GetTransformation().Move2DBy(Vector2f(100.0f, 419.0f));
	textMat = new Text();
	textMat->setFont("Lato-Regular.ttf", 14);
	textMat->setText_ThSafe("Wentylator");
	TextWentylator->AddComponent(textMat);
	periferalMenu->AddChild(TextWentylator);
	//*/
}

int main(int argc, char** argv) {

	OGLESYSTEMS::init(argc, argv, 1024, 600, "OGLE by Artur Matkowski");
	const char* profilingHost = getenv("OGLE_PROFILING_HOST");
	if(profilingHost)
	{
		const char* profilingPort = getenv("OGLE_PROFILING_PORT");
		OGLESYSTEMS::ProvideProfilingOptions(profilingHost, profilingPort ? atoi(profilingPort) : 9000);
	}


	Text* textMat;

	GameObject* RefBG = new GameObject("background");
	RefBG->AddComponent(new TexturedShadedMaterial("background.png"));
	OGLESYSTEMS::pushNodeTo2DHierarchy(RefBG);


	GameObject* periferalMenu = new GameObject("periferalMenu");
	OGLESYSTEMS::pushNodeTo2DHierarchy(periferalMenu);

	SetupPeriferalMenu(periferalMenu);

///////////////////////////
	
/*
	GameObject* TextV2Test = new GameObject("TextV2Test");
	TextV2Test->GetTransformation().Move2DBy(Vector2f(0.0f, 100.0f));
	TextV2* textMat2 = new TextV2();
	textMat2->setFont("Lato-Regular.ttf", 20);
	textMat2->setText_ThSafe("Tyra");
	TextV2Test->AddComponent(textMat2);
	OGLESYSTEMS::pushNodeTo2DHierarchy(TextV2Test);
*/

	GameObject* TempCO = new GameObject("TempCO");
	TempCO->GetTransformation().Move2DBy(Vector2f(480.0f, 226.0f));
	textMat = new Text();
	textMat->setFont("Lato-Regular.ttf", 20);
	textMat->setText_ThSafe("Gyra");
	TempCO->AddComponent(textMat);
	OGLESYSTEMS::pushNodeTo2DHierarchy(TempCO);



	GameObject* TempPow = new GameObject("TempPow");
	TempPow->GetTransformation().Move2DBy(Vector2f(470.0f, 386.0f));
	textMat = new Text();
	textMat->setFont("Lato-Regular.ttf", 20);
	textMat->setText_ThSafe("68C");
	TempPow->AddComponent(textMat);
	OGLESYSTEMS::pushNodeTo2DHierarchy(TempPow);



	GameObject* TempPieca = new GameObject("TempPieca");
	TempPieca->GetTransformation().Move2DBy(Vector2f(600.0f, 386.0f));
	textMat = new Text();
	textMat->setFont("Lato-Regular.ttf", 20);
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



	OGLESYSTEMS::EventSystem.RegisterCallback(KEYBORDEVENT, OnKeyboardDown, 0);


	OGLESYSTEMS::start(30);

	return 0;
}









