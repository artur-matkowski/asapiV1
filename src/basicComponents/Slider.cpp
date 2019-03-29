#include "Slider.hpp"
#include "morph.hpp"
#include "OgleSystems.hpp"

void Slider::OnAttach(GameObject & _go)
{
	go = &_go;


	GameObject* toggleBG = new GameObject("togleOn");
	knob = new GameObject("toggleKnob");

	go->AddChild(toggleBG);
	go->AddChild(knob);

	mat = new TexturedMaterial("assets/sliderKnobb.png");

	knob->AddComponent(mat);

	float texW = mat->GetWidth();
	float texH = mat->GetHeight();

	OGLESYSTEMS::EventSystem.registerEvent(MOUSEEVENT, Slider::OnMouseClicked, this);

	go->AddComponent(new BoxColider(Vector3f(-32.0, 16.0, 0.0), Vector3f(m_stop.x + 32.0, 16.0, 0.0), 20));
}
Slider::Slider(Vector2f span)
	:m_start(Vector2f(0.0, 0.0))
	,m_stop(span)
{

}

void Slider::OnMouseDragged(OGLESYSTEMS::EVENT::EVENTDATABASE * _data, void* _pointer)
{
	MouseEventData * data = (MouseEventData*)_data;
	Slider* _this = (Slider*)_pointer;


	float mouseX = (float)data->x;
	float mouseY = (float)data->y;

	//LOG_DEBUG("togle mouse clicked event inside x:%d y:%d", data->x, data->y);

	glPushMatrix();

	_this->go->glRecursiveTransform();

	Vector2f p0 = World2ScreenSpace(Vector3f(_this->m_start.x, _this->m_start.y, 0.0));
	Vector2f p1 = World2ScreenSpace(Vector3f(_this->m_stop.x, _this->m_stop.y, 0.0));

	glPopMatrix(); 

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
	_this->knob->GetTransformation().Move2DTo(lerp(_this->m_start, _this->m_stop, 1.0-_this->state));
	_this->knob->GetTransformation().Move2DBy(Vector2f(_this->mat->GetWidth() * -0.5, 0.0));

	if(_this->OnChangeValue!=0)
		_this->OnChangeValue(_this->state);
	
}
void Slider::OnMouseClicked(OGLESYSTEMS::EVENT::EVENTDATABASE * _data, void* _pointer)
{
	MouseEventData * data = (MouseEventData*)_data;
	Slider* _this = (Slider*)_pointer;

	if(data->state == GLUT_DOWN)
	{
		OGLESYSTEMS::EventSystem.registerEvent(MOUSEMOVEMENTACTIVE, OnMouseDragged, _pointer);
	}
	else if(data->state == GLUT_UP)
	{
		OGLESYSTEMS::EventSystem.unRegisterEvent(MOUSEMOVEMENTACTIVE, OnMouseDragged, _pointer);
	}

	if(data->state == GLUT_DOWN)
	{
		float mouseX = (float)data->x;
		float mouseY = (float)data->y;
		Colider* colider = (Colider*)_this->go->GetColider();
		bool isPointed = colider->IsPointed(mouseX, mouseY);

		if(isPointed)
		{
			//LOG_DEBUG("togle mouse clicked event inside x:%d y:%d", data->x, data->y);

			glPushMatrix();

			_this->go->glRecursiveTransform();

			Vector2f p0 = World2ScreenSpace(Vector3f(_this->m_start.x, _this->m_start.y, 0.0));
			Vector2f p1 = World2ScreenSpace(Vector3f(_this->m_stop.x, _this->m_stop.y, 0.0));

			glPopMatrix(); 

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
			_this->knob->GetTransformation().Move2DTo(lerp(_this->m_start, _this->m_stop, 1.0-_this->state));
			_this->knob->GetTransformation().Move2DBy(Vector2f(_this->mat->GetWidth() * -0.5, 0.0));

			if(_this->OnChangeValue!=0)
				_this->OnChangeValue(_this->state);
		}
		else
		{
		}
	}
}


void Slider::Update(float deltaTime)
{
	mut.lock();
	bool dirty = isdirty;
	isdirty = false;
	mut.unlock();

	if(dirty)
	{
		this->knob->GetTransformation().Move2DTo(lerp(this->m_start, this->m_stop, 1.0-this->state));
		this->knob->GetTransformation().Move2DBy(Vector2f(this->mat->GetWidth() * -0.5, 0.0));
	}

}

void Slider::SetOnChangeValueFunc(OnChangeValueFunc func)
{
	OnChangeValue = func;
}
void Slider::SetState_ThSafe(float _state)
{
	mut.lock();
	state = _state;
	isdirty = true;
	mut.unlock();
}

float Slider::GetState_ThSafe()
{
	float ret;
	mut.lock();
	ret = state;
	mut.unlock();

	return ret;
}
