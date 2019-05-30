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

	mat = new TexturedMaterial("sliderKnobb.png");

	knob->AddComponent(mat);

	float texW = mat->GetWidth();
	float texH = mat->GetHeight();

	OGLESYSTEMS::EventSystem.RegisterCallback(MOUSEEVENT, Slider::OnMouseClicked, this);

	//go->AddComponent(new BoxColider(Vector2f(-32.0, 16.0), Vector2f(m_stop.x + 32.0, 16.0), 35));
}
Slider::Slider(Vector2f span)
	:m_start(Vector2f(0.0, 0.0))
	,m_stop(span)
{

}

void Slider::OnMouseDragged(EVENTDATABASE * _data, void* _pointer)
{
	/*
	MouseMoutionData * data = (MouseMoutionData*)_data;
	Slider* _this = (Slider*)_pointer;


	float mouseX = (float)data->x;
	float mouseY = (float)data->y;

	//LOG_DEBUG("togle mouse clicked event inside x:%d y:%d", data->x, data->y);

	Vector4f P0 = *_this->go->GetTransformation().GetModelViewMatrix() * Vector4f(_this->m_start.x, _this->m_start.y, 0.0f, 1.0f);
	Vector4f P1 = *_this->go->GetTransformation().GetModelViewMatrix() * Vector4f(_this->m_stop.x, _this->m_stop.y, 0.0f, 1.0f);

	Vector2f p0 = Vector2f(P0.x, -P0.y);
	Vector2f p1 = Vector2f(P1.x, -P1.y);


	Vector2f diff = p0 - p1;

	if(diff.y == 0)
	{
		if(mouseX <= p0.x) //if defiding by zero
		{
			_this->SetState_ThSafe(0.0f);
		}
		else if(mouseX >= p1.x) //if defiding by zero
		{
			_this->SetState_ThSafe(1.0f);
		}
		else
		{
			_this->SetState_ThSafe( (mouseX - p0.x) / (p1.x - p0.x) );
		}
	}
	else
	{
		double a = (p0.y - p1.y) / (p0.x - p1.x);
		double b = p0.y - a*p0.x;

		double a1 = -1.0/a;
		double b1 = mouseY - a1 * mouseX;

		double x3 = (b - b1) / (a1 - a);
		double y3 = a*x3 + b;

		//double d = sqrt((mouseY-y3)*(mouseY-y3) + (mouseX-x3)*(mouseX-x3));

		double d0 = sqrt((p0.y-y3)*(p0.y-y3) + (p0.x-x3)*(p0.x-x3));
		double d1 = sqrt((p1.y-y3)*(p1.y-y3) + (p1.x-x3)*(p1.x-x3));
		double dp01 = sqrt((p1.y-p0.y)*(p1.y-p0.y) + (p1.x-p0.x)*(p1.x-p0.x));

		if(d0 >= dp01)
		{
			_this->SetState_ThSafe(1.0f);
		}
		else if(d1 >= dp01) // length from cursor to max greater/equal to length min to max
		{
			_this->SetState_ThSafe(0.0f);
		}
		else
		{
			_this->SetState_ThSafe(d0 / dp01);
		}				
	}
	*/
}
void Slider::OnMouseClicked(EVENTDATABASE * _data, void* _pointer)
{/*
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
		float mouseX = (float)data->x;
		float mouseY = (float)data->y;
		Colider* colider = (Colider*)_this->go->GetColider();
		bool isPointed = colider->IsPointed(mouseX, mouseY);

		if(isPointed)
		{
			OGLESYSTEMS::EventSystem.RegisterCallback(MOUSEMOVEMENTACTIVE, OnMouseDragged, _pointer);
			_this->isDragRegistered = true;
			//LOG_DEBUG("togle mouse clicked event inside x:%d y:%d", data->x, data->y);

			Vector4f P0 = *_this->go->GetTransformation().GetModelViewMatrix() * Vector4f(_this->m_start.x, _this->m_start.y, 0.0f, 1.0f);
			Vector4f P1 = *_this->go->GetTransformation().GetModelViewMatrix() * Vector4f(_this->m_stop.x, _this->m_stop.y, 0.0f, 1.0f);

			Vector2f p0 = Vector2f(P0.x, -P0.y);
			Vector2f p1 = Vector2f(P1.x, -P1.y);

			Vector2f diff = p0 - p1;

			if(diff.y == 0)
			{
				if(mouseX <= p0.x) //if defiding by zero
				{
					_this->SetState_ThSafe(0.0f);
				}
				else if(mouseX >= p1.x) //if defiding by zero
				{
					_this->SetState_ThSafe(1.0f);
				}
				else
				{
					_this->SetState_ThSafe( (mouseX - p0.x) / (p1.x - p0.x) );
				}
			}
			else
			{
				double a = (p0.y - p1.y) / (p0.x - p1.x);
				double b = p0.y - a*p0.x;

				double a1 = -1.0/a;
				double b1 = mouseY - a1 * mouseX;

				double x3 = (b - b1) / (a1 - a);
				double y3 = a*x3 + b;

				//double d = sqrt((mouseY-y3)*(mouseY-y3) + (mouseX-x3)*(mouseX-x3));

				double d0 = sqrt((p0.y-y3)*(p0.y-y3) + (p0.x-x3)*(p0.x-x3));
				double d1 = sqrt((p1.y-y3)*(p1.y-y3) + (p1.x-x3)*(p1.x-x3));
				double dp01 = sqrt((p1.y-p0.y)*(p1.y-p0.y) + (p1.x-p0.x)*(p1.x-p0.x));

				if(d0 >= dp01)
				{
					_this->SetState_ThSafe(1.0f);
				}
				else if(d1 >= dp01) // length from cursor to max greater/equal to length min to max
				{
					_this->SetState_ThSafe(0.0f);
				}
				else
				{
					_this->SetState_ThSafe(d0 / dp01);
				}				
			}


			if(_this->OnChangeValue!=0)
				_this->OnChangeValue(_this->targetState);

		}
		else
		{
		}
	}*/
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
