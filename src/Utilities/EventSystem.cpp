#include "EventSystem.hpp"
#include <string>

using std::string;

template <typename T>
void EventMap<T>::RegisterCallback(T et, eventFunc ef, void* target)
{
	eventMap[et].RegisterCallback(ef, target);

	/*
	if(target!=0)
		LOG_DEBUG("registerEvent on GO: %s", ((ComponentBase*)target)->getGoName().c_str() );
		*/
}

template <typename T>
void EventMap<T>::UnregisterCallback(T et, eventFunc ef, void* target)
{
	eventMap[et].UnregisterCallback(ef, target);
}

template class EventMap<int>;
template class EventMap<string>;