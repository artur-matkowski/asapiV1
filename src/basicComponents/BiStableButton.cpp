#include "BiStableButton.hpp"
#include "OgleSystems.hpp"

BiStableButton::BiStableButton(float _width, float _height)
	:width(_width)
	,height(_height)
{
}

void BiStableButton::OnAttach(GameObject & _go)
{
	go = &_go;
	
	OGLESYSTEMS::EventSystem.RegisterCallback(MOUSEEVENT, BiStableButton::OnGlobalMouseClicked, this);

	//_go.AddComponent(new BoxColider(Vector2f(0.0f, height), height, Vector2f(width, 0.0f), width ));
}

void BiStableButton::Update(float deltaTime)
{

}


void BiStableButton::OnGlobalMouseClicked(EVENTDATABASE * _data, void* _pointer)
{
	/*
	MouseEventData * data = (MouseEventData*)_data;
	BiStableButton* _this = (BiStableButton*)_pointer;

	if(data->state == GLUT_DOWN)
	{
		glm::vec2 mouse = glm::vec2((float)data->x, (float)data->y);
		glm::vec2 mouseOut;

		Colider* colider = (Colider*)_this->go->GetColider();
		bool isPointed = colider->IsPointed(mouse, mouseOut);

		if(isPointed)
		{
			BiStableButtonClickedEventData eventData;

			eventData.newState = _this->currentState = !_this->currentState;

			_this->onMouseClicked.Invoke(&eventData);
		}
	}
	*/
}


void BiStableButton::RegisterCallback(eventFunc func, void* target)
{
	onMouseClicked.RegisterCallback(func, target);
}
void BiStableButton::UnregisterCallback(eventFunc func, void* target)
{
	onMouseClicked.UnregisterCallback(func, target);
}