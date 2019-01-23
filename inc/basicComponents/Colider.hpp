#ifndef H_COLIDER
#define H_COLIDER
#include "OGLE.hpp"

class Colider : public ComponentBase
{
	typedef void (*eventFunc)(OGLESYSTEMS::EVENT::EVENTDATABASE &, void* target);

	std::map<eEventType, vector<pair<eventFunc, void*>>> eventMap;

public:
	ComponentType ComponentTypeID()
	{
		return COLIDER;
	}

	void Init(GameObject &);

	void Update(GameObject &, float deltaTime);


	void registerEvent(eEventType et, eventFunc ef, void* target);

	static void ColiverEventInvoker(OGLESYSTEMS::EVENT::EVENTDATABASE & data, void* target);
};

#endif