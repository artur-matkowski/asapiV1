#include "Colider.hpp"

void Colider::Init(GameObject &)
{
}

void Colider::Update(GameObject &, float deltaTime)
{
	
}


void Colider::registerEvent(eEventType et, eventFunc ef, void* target)
{
	OGLESYSTEMS::EventSystem.registerEvent(et, ColiverEventInvoker, this);
	eventMap[et].push_back(pair<eventFunc, void*>(ef, target));
}

void Colider::ColiverEventInvoker(OGLESYSTEMS::EVENT::EVENTDATABASE & data, void* target)
{
	//TODO check colision condition
/*
	int size = ((Colider*)target)->eventMap.size();

	for(int i=0; i<size; ++i)
	{
		((Colider*)target)->eventMap[e][i].first(data, ((Colider*)target)->eventMap[e][i].second);
	}*/
}