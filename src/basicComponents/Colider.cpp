#include "Colider.hpp"

void Colider::Init(GameObject &)
{
}

void Colider::Update(GameObject &, float deltaTime)
{
	
}


void Colider::registerEvent(eEventType et, eventFunc ef, void* target)
{
	OGLESYSTEMS::getobj().EventSystem.registerEvent(et, ColiverEventInvoker, this);
	eventMap[et].push_back(pair<eventFunc, void*>(ef, target));
}

void Colider::ColiverEventInvoker(EVENTDATABASE & data, void* target)
{
	//TODO check colision condition

	int size = ((Colider*)target)->eventMap.size();

	for(int i=0; i<eventMap[e].size(); ++i)
	{
		((Colider*)target)->eventMap[e][i].first(data, eventMap[e][i].second);
	}
}