#include "Slider.hpp"
#include "morph.hpp"

void Slider::Init(GameObject & _go)
{
	go = &_go;


	GameObject* toggleBG = new GameObject("togleOn");
	knob = new GameObject("toggleKnob");

	go->AddChild(toggleBG);
	go->AddChild(knob);

	TexturedMaterial* mat = new TexturedMaterial("assets/sliderKnobb.png");

	knob->AddComponent(mat);

	float texW = mat->GetWidth();
	float texH = mat->GetHeight();

	go->GetPivotTransformation().Move2DTo(Vector2f(texW, texH));


	OGLESYSTEMS::EventSystem.registerEvent(MOUSEEVENT, Slider::OnMouseClicked, this);
}
Slider::Slider(Vector2f _start, Vector2f _stop)
	:m_start(_start)
	,m_stop(_stop)
{

}

void Slider::OnMouseClicked(OGLESYSTEMS::EVENT::EVENTDATABASE * _data, void* _pointer)
{
	MouseEventData * data = (MouseEventData*)_data;
	Slider* _this = (Slider*)_pointer;

	if(data->state == GLUT_DOWN)
	{
		float mouseX = (float)data->x;
		float mouseY = (float)data->y;
		Colider* colider = (Colider*)_this->go->GetColider();
		bool isPointed = colider->IsPointed(mouseX, mouseY);

		if(isPointed)
		{
			//LOG_DEBUG("togle mouse clicked event inside x:%d y:%d", data->x, data->y);
			Vector2f diff = _this->m_stop - _this->m_start;

			if(diff.y == 0)
			{
				if(mouseX <= _this->m_start.x) //if defiding by zero
				{
					_this->state = 0.0f;
				}
				else if(mouseX >= _this->m_stop.x) //if defiding by zero
				{
					_this->state = 1.0f;
				}
				else
				{
					_this->state = (mouseX - _this->m_start.x) / (_this->m_stop.x - _this->m_start.x);
				}
			}
			else
			{
				Vector2f p0 = _this->m_start;
				Vector2f p1 = _this->m_stop;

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
					_this->state = 1.0f;
				}
				else if(d1 >= dp01) // length from cursor to max greater/equal to length min to max
				{
					_this->state = 0.0f;
				}
				else
				{
					_this->state = d0 / dp01;
				}				
			}
			_this->knob->GetTransformation().Move2DTo(lerp(_this->m_start, _this->m_start, _this->state));
		}
		else
		{
			//LOG_DEBUG("togle mouse clicked event outside x:%d y:%d", data->x, data->y);
		}
	}
}


void Slider::Update(float deltaTime)
{
}

void Slider::SetSlider(float val)
{
	this->state = val;
}