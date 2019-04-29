#include "Slimak.hpp"

void Slimak::OnAttach(GameObject & _go)
{
	go = &_go;

	//mat = new SlimakMaterial();
	slimakMat = new ShadedMaterial("slimak", {new Uniform<float, 1>("state"), 
												new Uniform<Vector3f, 1>("color")});

	(*(Uniform<Vector3f, 1>*) slimakMat->GetUniform("color"))[0] = Vector3f(1.0f, 1.0f, 1.0f);

	go->AddComponent(slimakMat);

	//GameObject* test = new GameObject("new shaded material test");
	//test->AddComponent(slimakMat);
	//go->AddChild(test);
	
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

	//mat->setState(state);

	(*(Uniform<float, 1>*) slimakMat->GetUniform("state"))[0] = state;

}


void Slimak::SetSlimakTempo_ThSafe(float _tempo)
{
	mut.lock();
	tempo = _tempo;
	mut.unlock();

	if(_tempo!=0.0f)
	{
		//mat->setColor(Vector3f(0.4, 0.62, 1.0));
		(*(Uniform<Vector3f, 1>*) slimakMat->GetUniform("color"))[0] = Vector3f(0.4, 0.62, 1.0);
	}
	else
	{
		//mat->setColor(Vector3f(0.1, 0.3, 0.5));
		(*(Uniform<Vector3f, 1>*) slimakMat->GetUniform("color"))[0] = Vector3f(0.1, 0.3, 0.5);
	}
}