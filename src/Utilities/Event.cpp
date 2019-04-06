#include "Event.hpp"



void Event::RegisterCallback(eventFunc ef, void* target)
{
	m_onEvent.push_back(pair<eventFunc, void*>(ef, target));
	/*
	if(target!=0)
		LOG_DEBUG("registerEvent on GO: %s", ((ComponentBase*)target)->getGoName().c_str() );
		*/
}

void Event::UnregisterCallback(eventFunc ef, void* target)
{
	for (vector<pair<eventFunc, void*>>::iterator it = m_onEvent.begin() ; it != m_onEvent.end(); ++it)
	{
		if(it->first == ef && it->second == target)
		{
			m_onEvent.erase(it);
			/*
			if(target!=0)
				LOG_DEBUG("unRegisterEvent on GO: %s", ((ComponentBase*)target)->getGoName().c_str() );
				*/
			break;
		}
	}
}