#include "Slimak.hpp"

void Slimak::OnAttach()
{
	slimakMat = new SlimakMaterial();

	slimakMat->SetColor(Vector3f(0.05f, 0.47f, 0.65f));
	//slimakMat->SetColor(Vector3f(1.0f, 0.47f, 0.65f));
	slimakMat->SetState(1.0f);

	go->AddComponent(slimakMat);	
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
	mut.unlock();


	slimakMat->SetState(state);
	//LOG_DEBUG("slimakstate %f", state);
}


void Slimak::SetSlimakTempo_ThSafe(float _tempo)
{
	mut.lock();
	tempo = _tempo;
	mut.unlock();

	if(_tempo==0.0f)
	{
		slimakMat->SetColor(Vector3f(0.05f, 0.47f, 0.65f));
	}
	else
	{
		slimakMat->SetColor(Vector3f(0.78f, 0.91f, 0.99f));
	}
}
