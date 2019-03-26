#include "Slimak.hpp"

void Slimak::OnAttach(GameObject & _go)
{
	go = &_go;

	mat = new ShadedMaterial();
	go->AddComponent(mat);

	SetSlimakState(false);
}



void Slimak::Update(float deltaTime)
{
	state += deltaTime * tempo;
	if(state > 1.0)
		state -= 1.0;	
	else if(state < 0.0)
		state += 1.0;

	mat->setState(state);
}

void Slimak::SetSlimakState(bool active)
{
	if(active)
	{
		mat->setColor(Vector3f(0.4, 0.62, 1.0));
	}
	else
	{
		mat->setColor(Vector3f(0.1, 0.3, 0.5));
	}
}

Slimak::Slimak(float _tempo)
{
	tempo = _tempo;
}