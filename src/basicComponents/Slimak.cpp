#include "Slimak.hpp"

void Slimak::OnAttach(GameObject & _go)
{
	go = &_go;

	mat = new ShadedMaterial();
	go->AddComponent(mat);
}


Slimak::Slimak(float _tempo)
{
	tempo = _tempo;
}

void Slimak::Update(float deltaTime)
{
	mut.lock();
	state += deltaTime * tempo;
	if(state > 1.0)
		state -= 1.0;	
	else if(state < 0.0)
		state += 1.0;

	mat->setState(state);
	mut.unlock();
}


void Slimak::SetSlimakTempo_ThSafe(float _tempo)
{
	mut.lock();
	tempo = _tempo;
	mut.unlock();

	if(_tempo!=0.0)
	{
		mat->setColor(Vector3f(0.4, 0.62, 1.0));
	}
	else
	{
		mat->setColor(Vector3f(0.1, 0.3, 0.5));
	}
}