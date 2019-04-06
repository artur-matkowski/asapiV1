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

	_go.AddComponent(new BoxColider(Vector3f(0.0f, height * 0.5f, 0.0f), Vector3f(width, height * 0.5f, 0.0f), height * 0.5f));
}

void BiStableButton::Update(float deltaTime)
{

}


void BiStableButton::OnGlobalMouseClicked(EVENTDATABASE * _data, void* _pointer)
{
	MouseEventData * data = (MouseEventData*)_data;
	BiStableButton* _this = (BiStableButton*)_pointer;

	if(data->state == GLUT_DOWN)
	{
		Colider* colider = (Colider*)_this->go->GetColider();
		bool isPointed = colider->IsPointed((float)data->x, (float)data->y);

		if(isPointed)
		{
			BiStableButtonClickedEventData eventData;

			eventData.newState = _this->currentState = !_this->currentState;

			_this->onMouseClicked.Invoke(&eventData);
		}
	}
	
}


void BiStableButton::RegisterCallback(eventFunc func, void* target)
{
	onMouseClicked.RegisterCallback(func, target);
}
void BiStableButton::UnregisterCallback(eventFunc func, void* target)
{
	onMouseClicked.UnregisterCallback(func, target);
}