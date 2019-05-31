#include "MonoStableButton.hpp"
#include "OgleSystems.hpp"

MonoStableButton::MonoStableButton(float _width, float _height)
	:width(_width)
	,height(_height)
{
}

void MonoStableButton::OnAttach(GameObject & _go)
{
	go = &_go;
	
	OGLESYSTEMS::EventSystem.RegisterCallback(MOUSEEVENT, MonoStableButton::OnGlobalMouseClicked, this);

	//_go.AddComponent(new BoxColider(Vector2f(0.0f, height), height, Vector2f(width, 0.0f), width ));
}

void MonoStableButton::Update(float deltaTime)
{

}


void MonoStableButton::OnGlobalMouseClicked(EVENTDATABASE * _data, void* _pointer)
{
	/*
	MouseEventData * data = (MouseEventData*)_data;
	MonoStableButton* _this = (MonoStableButton*)_pointer;

	if(data->state == GLUT_DOWN)
	{
		glm::vec2 mouse = glm::vec2((float)data->x, (float)data->y);
		glm::vec2 mouseOut;

		Colider* colider = (Colider*)_this->go->GetColider();
		bool isPointed = colider->IsPointed(mouse, mouseOut);
		
		if(isPointed)
		{
			MonoStableButtonClickedEventData eventData;

			_this->onMouseClicked.Invoke(&eventData);
		}
	}
	*/
}


void MonoStableButton::RegisterCallback(eventFunc func, void* target)
{
	onMouseClicked.RegisterCallback(func, target);
}
void MonoStableButton::UnregisterCallback(eventFunc func, void* target)
{
	onMouseClicked.UnregisterCallback(func, target);
}