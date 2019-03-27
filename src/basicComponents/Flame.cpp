#include "Flame.hpp"

void Flame::OnAttach(GameObject & _go)
{
	go = &_go;

	mat = new FlameMaterial();
	go->AddComponent(mat);
}


Flame::Flame()
{
	
}

void Flame::Update(float deltaTime)
{
	mat->Update(deltaTime);
}