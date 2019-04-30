#include "Slimak.hpp"

void Slimak::OnAttach(GameObject & _go)
{
	go = &_go;

	slimakMat = new ShadedMaterial("slimak", Vector2f(90.0f, 30.0f), {new Uniform<float, 1>("state"), 
												new Uniform<Vector3f, 1>("color")});

	(*(Uniform<Vector3f, 1>*) slimakMat->GetUniform("color"))[0] = Vector3f(0.05f, 0.47f, 0.65f);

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

	(*(Uniform<float, 1>*) slimakMat->GetUniform("state"))[0] = state;

}


void Slimak::SetSlimakTempo_ThSafe(float _tempo)
{
	mut.lock();
	tempo = _tempo;
	mut.unlock();

	if(_tempo==0.0f)
	{
		(*(Uniform<Vector3f, 1>*) slimakMat->GetUniform("color"))[0] = Vector3f(0.05f, 0.47f, 0.65f);
	}
	else
	{
		(*(Uniform<Vector3f, 1>*) slimakMat->GetUniform("color"))[0] = Vector3f(0.78f, 0.91f, 0.99f);
	}
}