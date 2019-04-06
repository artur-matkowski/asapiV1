#ifndef H_EventMap
#define H_EventMap
#include "Event.hpp"
#include <map>

using std::map;

template <typename T>
class EventMap
{
protected:
	map<T, Event> eventMap;

public:
	void RegisterCallback(T et, eventFunc ef, void* target);
	void UnregisterCallback(T et, eventFunc ef, void* target);
	
	inline void Invoke(T et, EVENTDATABASE * data)
	{
		eventMap[et].Invoke(data);
	}
};

#endif
