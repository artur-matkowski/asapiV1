#include "Slider.hpp"
#include "OgleSystems.hpp"
#include "AdditionalMathFunctions.hpp"

void Slider::OnAttach(GameObject & _go)
{
	go = &_go;


	GameObject* toggleBG = new GameObject("togleOn");
	knob = new GameObject("toggleKnob");

	go->AddChild(toggleBG);
	go->AddChild(knob);

	mat = new TexturedShadedMaterial("sliderKnobb.png");

	knob->AddComponent(mat);

	float texW = mat->GetWidth();
	float texH = mat->GetHeight();

	OGLESYSTEMS::EventSystem.RegisterCallback(MOUSEEVENT, Slider::OnMouseClicked, this);

	//go->AddComponent(new BoxColider(Vector2f(-32.0, 16.0), Vector2f(m_stop.x + 32.0, 16.0), 35));
	go->AddComponent(new BoxColider(Vector2f(m_stop.x, 35.0f), Vector2f(0.0f, 0.0f)));
}
Slider::Slider(Vector2f span)
	:m_start(Vector2f(0.0, 0.0))
	,m_stop(span)
{

}

void Slider::OnMouseDragged(EVENTDATABASE * _data, void* _pointer)
{
	
	MouseMoutionData * data = (MouseMoutionData*)_data;
	Slider* _this = (Slider*)_pointer;

	glm::vec2 mouse = glm::vec2((float)data->x, (float)data->y);
	glm::vec2 mouseOut;

	Colider* colider = (Colider*)_this->go->GetColider();
	bool isPointed = colider->IsPointed(mouse, mouseOut);

	_this->SetState_ThSafe( glm::clamp(mouseOut.x, 0.0f, 1.0f) );

	//LOG_DEBUG("OnMouseDragged.x:%.3f ", mouseOut.x);
	
}
void Slider::OnMouseClicked(EVENTDATABASE * _data, void* _pointer)
{
	MouseEventData * data = (MouseEventData*)_data;
	Slider* _this = (Slider*)_pointer;

	if(data->button != GLUT_LEFT_BUTTON)
		return;

	if(data->state == GLUT_UP && _this->isDragRegistered)
	{
		OGLESYSTEMS::EventSystem.UnregisterCallback(MOUSEMOVEMENTACTIVE, OnMouseDragged, _pointer);
		_this->isDragRegistered = false;

		if(_this->OnChangeValue!=0)
			_this->OnChangeValue(_this->targetState);
	}

	if(data->state == GLUT_DOWN)
	{
		glm::vec2 mouse = glm::vec2((float)data->x, (float)data->y);
		glm::vec2 mouseOut;

		Colider* colider = (Colider*)_this->go->GetColider();
		bool isPointed = colider->IsPointed(mouse, mouseOut);

		if(isPointed)
		{
			_this->SetState_ThSafe( glm::clamp(mouseOut.x, 0.0f, 1.0f) );

			OGLESYSTEMS::EventSystem.RegisterCallback(MOUSEMOVEMENTACTIVE, OnMouseDragged, _pointer);
			_this->isDragRegistered = true;
			//LOG_DEBUG("togle mouse clicked event inside x:%d y:%d", data->x, data->y);

			if(_this->OnChangeValue!=0)
				_this->OnChangeValue(_this->targetState);
		}
	}
}


void Slider::Update(float deltaTime)
{
	mut.lock();
	bool dirty = isdirty;
	mut.unlock();

	if(dirty)
	{
		mut.lock();
		state = lerp(state, targetState, 8.0f * deltaTime);
		mut.unlock();

		this->knob->GetTransformation().Move2DTo(lerp(this->m_start, this->m_stop, this->state));
		this->knob->GetTransformation().Move2DBy(Vector2f(this->mat->GetWidth() * -0.5, 0.0));

		mut.lock();
		if(abs(state - targetState) < 0.01)
		{
			isdirty = false;
		}
		mut.unlock();
	}

}

void Slider::SetOnChangeValueFunc(OnChangeValueFunc func)
{
	OnChangeValue = func;
}
void Slider::SetState_ThSafe(float _state)
{
	mut.lock();
	targetState = _state;
	isdirty = true;
	mut.unlock();
}

float Slider::GetState_ThSafe()
{
	float ret;
	mut.lock();
	ret = targetState;
	mut.unlock();

	return ret;
}
