#include "Toggle.hpp"
#include "morph.hpp"

void Toggle::Init(GameObject & _go)
{
	Texture* tex;

	go = &_go;


	FlatMesh minimalOff(96, 0, 128, 64);
	minimalOff.OverrideUvTange(0.75, 0.0, 1.0, 1.0);
	FlatMesh maximalOff(32, 0, 128, 64);
	maximalOff.OverrideUvTange(0.25, 0.0, 1.0, 1.0);

	FlatMesh minimalOn(0, 0, 96, 64);
	minimalOn.OverrideUvTange(0.0, 0.0, 0.75, 1.0);
	FlatMesh maximalOn(0, 0, 32, 64);
	maximalOn.OverrideUvTange(0.0, 0.0, 0.25, 1.0);

	Mesh* meshOn = new Mesh;
	Mesh* meshOff = new Mesh;
	Mesh* meshOnMin = new Mesh;
 	Mesh* meshOffMin = new Mesh;
	MeshFactory::Build(meshOn, maximalOn);
	MeshFactory::Build(meshOff, maximalOff);
	MeshFactory::Build(meshOnMin, minimalOn);
	MeshFactory::Build(meshOffMin, minimalOff);


	GameObject* goON = new GameObject("togleOn");
	goON->AddComponent(meshOn);

	go->AddChild(goON);

	goON->color = Vector3f(1.0, 1.0, 1.0);


	tex = new Texture("assets/togleOn.png");
	goON->AddComponent(tex);
	if(! tex->GetTexture().LoadedOk())
	{
		fprintf(stderr, "\nTexture loading error: %s", "assets/togleOn.png");
		fflush(stderr);
	}
	tex->GetTexture().PrepareTexture();


	///////////////////////

	GameObject* goOFF = new GameObject("togleOff");
	goOFF->AddComponent(meshOff);

	go->AddChild(goOFF);

	goOFF->color = Vector3f(1.0, 1.0, 1.0);


	tex = new Texture("assets/togleOff.png");
	goOFF->AddComponent(tex);
	if(! tex->GetTexture().LoadedOk())
	{
		fprintf(stderr, "\nTexture loading error: %s", "assets/togleOff.png");
		fflush(stderr);
	}
	tex->GetTexture().PrepareTexture();

	//go.GetTransformation().Move2DTo(Vector2f(256,0));

	///////////////////////

	morphOff = new Morph();
	go->AddComponent(morphOff);
	morphOff->SetMorph0(*meshOffMin);
	morphOff->SetMorph1(*meshOff);
	morphOff->SetTargetMorph(meshOff);


	morphOn = new Morph();
	go->AddComponent(morphOn);
	morphOn->SetMorph0(*meshOnMin);
	morphOn->SetMorph1(*meshOn);
	morphOn->SetTargetMorph(meshOn);
	
	//////////////////////////////////////////

	FlatMesh builder(32, 32);

	knob = new GameObject("toggleKnob");
 	Mesh* meshKnob = new Mesh;
	MeshFactory::Build(meshKnob, builder);
	knob->AddComponent(meshKnob);

	go->AddChild(knob);

	knob->color = Vector3f(1.0, 1.0, 1.0);
	knob->GetTransformation().Move2DTo(Vector2f(16,16));


	tex = new Texture("assets/knob.png");
	knob->AddComponent(tex);
	if(! tex->GetTexture().LoadedOk())
	{
		fprintf(stderr, "\nTexture loading error: %s", "assets/togleOn.png");
		fflush(stderr);
	}
	tex->GetTexture().PrepareTexture();

	OGLESYSTEMS::EventSystem.registerEvent(MOUSEEVENT, Toggle::OnMouseClicked, this);


	TextDS* text = new TextDS();
	text->setOffset(Vector2f(0,64));
	text->setFont("Test.ttf", 16);
	text->setFontDS("Test.ttf", 16);
	text->setText("Text");
	go->AddComponent(text);
}

void Toggle::OnMouseClicked(OGLESYSTEMS::EVENT::EVENTDATABASE * _data, void* _pointer)
{
	MouseEventData * data = (MouseEventData*)_data;
	Toggle* _this = (Toggle*)_pointer;

	if(data->state == GLUT_DOWN)
	{
		Colider* colider = (Colider*)_this->go->GetColider();
		//LOG_DEBUG("path: %s", _this->go->getPath().c_str());
		bool isPointed = colider->IsPointed((float)data->x, (float)data->y);

		if(isPointed)
		{
			//LOG_DEBUG("togle mouse clicked event inside x:%d y:%d", data->x, data->y);
			_this->Flip();
		}
		else
		{
			//LOG_DEBUG("togle mouse clicked event outside x:%d y:%d", data->x, data->y);
		}
	}

}


void Toggle::Update(float deltaTime)
{
	const float tempo = 5.0;
	bool morphing = false;

	if(transition < 1.0 && isOn)
	{
		transition += tempo * deltaTime;
		morphing = true;
	}
	else if(transition > 0.0 && !isOn)
	{
		transition -= tempo * deltaTime;
		morphing = true;
	}

	if(transition < 0.0)
		transition = 0.0;
	else if(transition > 1.0)
		transition = 1.0;

	if(morphing)
	{
		morphOff->DoMorph(transition);
		morphOn->DoMorph(transition);

		knob->GetTransformation().Move2DTo(Vector2f(lerp(80,16,transition),16));
	}

}

void Toggle::Flip()
{
	isOn = !isOn;
	//LOG_DEBUG("togle state %s", isOn ? "true" : "false");
}