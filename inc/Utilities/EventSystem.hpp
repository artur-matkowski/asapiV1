#ifndef H_EventMap
#define H_EventMap
#include "Event.hpp"
#include <map>
#include <string>

using std::map;
using std::string;

void printout(string s);
void printout(int s);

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
		//printout(et);
		eventMap[et].Invoke(data);
	}
};

#endif
