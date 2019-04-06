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

	_go.AddComponent(new BoxColider(Vector3f(0.0f, height * 0.5f, 0.0f), Vector3f(width, height * 0.5f, 0.0f), height * 0.5f));
}

void MonoStableButton::Update(float deltaTime)
{

}


void MonoStableButton::OnGlobalMouseClicked(EVENTDATABASE * _data, void* _pointer)
{
	MouseEventData * data = (MouseEventData*)_data;
	MonoStableButton* _this = (MonoStableButton*)_pointer;

	if(data->state == GLUT_DOWN)
	{
		Colider* colider = (Colider*)_this->go->GetColider();
		bool isPointed = colider->IsPointed((float)data->x, (float)data->y);

		if(isPointed)
		{
			MonoStableButtonClickedEventData eventData;

			_this->onMouseClicked.Invoke(&eventData);
		}
	}
	
}


void MonoStableButton::RegisterCallback(eventFunc func, void* target)
{
	onMouseClicked.RegisterCallback(func, target);
}
void MonoStableButton::UnregisterCallback(eventFunc func, void* target)
{
	onMouseClicked.UnregisterCallback(func, target);
}