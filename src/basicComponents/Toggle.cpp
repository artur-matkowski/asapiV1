#include "Toggle.hpp"
#include "morph.hpp"
#include "Materials.hpp"

void Toggle::Init(GameObject & _go)
{

	go = &_go;


	GameObject* toggleBG = new GameObject("togleOn");
	knob = new GameObject("toggleKnob");

	go->AddChild(toggleBG);
	go->AddChild(knob);

	mat = new TextureBlendMaterial("assets/toggleA.png", "assets/toggleB.png");

	LOG_DEBUG("jestem tu", 0);
	mat->SetBlendValue(0.0f);

	toggleBG->AddComponent(mat);
	knob->AddComponent(new TexturedMaterial("assets/toggleKnobb.png"));

	///////////////////////
	

	OGLESYSTEMS::EventSystem.registerEvent(MOUSEEVENT, Toggle::OnMouseClicked, this);

/////////////////////////////////////
	/*
	TextDS* text = new TextDS();
	text->setOffset(Vector2f(0,64));
	text->setFont("Test.ttf", 16);
	text->setFontDS("Test.ttf", 16);
	text->setText("Text");
	go->AddComponent(text);
	*/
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
		mat->SetBlendValue(transition);

		knob->GetTransformation().Move2DTo(Vector2f(lerp(10,32,transition),0));
	}

}

void Toggle::Flip()
{
	isOn = !isOn;
	//LOG_DEBUG("togle state %s", isOn ? "true" : "false");
}