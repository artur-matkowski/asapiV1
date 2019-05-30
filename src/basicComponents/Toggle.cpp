#include "Toggle.hpp"
#include "Materials.hpp"
#include "OgleSystems.hpp"
#include "AdditionalMathFunctions.hpp"

void Toggle::OnAttach(GameObject & _go)
{
	go = &_go;


	GameObject* toggleBG = new GameObject("togleOn");
	knob = new GameObject("toggleKnob");

	go->AddChild(toggleBG);
	go->AddChild(knob);

	mat = new TextureBlendMaterial("toggleA.png", "toggleB.png");

	mat->SetBlendValue(0.0f);

	toggleBG->AddComponent(mat);
	knob->AddComponent(new TexturedMaterial("toggleKnobb.png"));


	OGLESYSTEMS::EventSystem.RegisterCallback(MOUSEEVENT, Toggle::OnMouseClicked, this);


	//_go.AddComponent(new BoxColider(Vector3f(6.0, 16.0, 0.0), Vector3f(72.0, 16.0, 0.0), 30));
	_go.AddComponent(new BoxColider(Vector2f(72.0, 0.0), 30.0f, Vector2f(0.0, 16.0), 36));
}

void Toggle::OnMouseClicked(EVENTDATABASE * _data, void* _pointer)
{
	MouseEventData * data = (MouseEventData*)_data;
	Toggle* _this = (Toggle*)_pointer;

	if(data->state == GLUT_DOWN)
	{
	glm::vec2 mouse = glm::vec2((float)data->x, (float)data->y);
		glm::vec2 mouseOut;

		Colider* colider = (Colider*)_this->go->GetColider();
		bool isPointed = colider->IsPointed(mouse, mouseOut);
		/*
		if(isPointed)
		{
			//LOG_DEBUG("togle mouse clicked event inside x:%d y:%d", data->x, data->y);
			_this->mut.lock();
			bool state = _this->isOn = !_this->isOn;
			_this->mut.unlock();

			if(_this->onFlip!=0)
				_this->onFlip(state);
		}
		else
		{
			//LOG_DEBUG("togle mouse clicked event outside x:%d y:%d", data->x, data->y);
		}*/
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


void Toggle::SetOnFlipFunc(OnFlipFunc func)
{
	onFlip = func;
}
void Toggle::SetState_ThSafe(bool state)
{
	mut.lock();
	isOn = state;
	mut.unlock();
}

bool Toggle::GetState_ThSafe()
{
	bool ret;
	mut.lock();
	ret = isOn;
	mut.unlock();

	return ret;
}
