#ifndef H_Event
#define H_Event
#include <vector>
//#include <pair>

using std::vector;
using std::pair;


class EVENTDATABASE
{};

typedef void (*eventFunc)(EVENTDATABASE *, void* target);



class Event
{
protected:
	std::vector< pair<eventFunc, void*> > m_onEvent;

public:

	inline void Invoke(EVENTDATABASE* data)
	{
		for(int i=0; i<m_onEvent.size(); ++i)
		{
			m_onEvent[i].first(data, m_onEvent[i].second);
		}
	}
	void RegisterCallback(eventFunc func, void* target);
	void UnregisterCallback(eventFunc func, void* target);
};

#endif
