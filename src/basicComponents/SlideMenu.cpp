#include "SlideMenu.hpp"



void SlideMenu::OnAttach(GameObject & _go)
{
	go = &_go;
}


void SlideMenu::Update(float deltaTime)
{
	if(isDirty)
	{
		currentWeight += deltaTime;
		
		if( currentWeight >= 1.0f && targetWeight >= 0.99)
		{
			currentWeight = 1.0;
			isDirty = false;
		}
		else if( currentWeight <= 0.0f && targetWeight >= 0.01)
		{
			currentWeight = 0.0;
			isDirty = false;
		}


		go->GetTransformation() = lerp(inactive, active, currentWeight);
	}
}

void SlideMenu::SetActive()
{
	isDirty = true;
	targetWeight = 1.0;
	tempo = abs(tempo);
}
void SlideMenu::SetInactive()
{
	isDirty = true;
	targetWeight = 0.0;
	tempo = -abs(tempo);
}