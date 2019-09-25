#ifndef H_MonoStableButton
#define H_MonoStableButton
#include "GameObject.hpp"
#include "Event.hpp"
/*
class MonoStableButtonClickedEventData: public EVENTDATABASE
{
public:
	virtual int sizeofMe()
	{
		return sizeof(MonoStableButtonClickedEventData);
	}
};


class MonoStableButton: public Component<MonoStableButton>
{
	Event onMouseClicked;

	float width = -1.0f;
	float height = -1.0f;

	static void OnGlobalMouseClicked(EVENTDATABASE * , void* );
public:

	MonoStableButton(float width, float height);

	ComponentType ComponentTypeID()
	{
		return GENERALCOMPONENT;
	}

	void OnAttach();

	void Update(float deltaTime);


	void RegisterCallback(eventFunc func, void* target);
	void UnregisterCallback(eventFunc func, void* target);
};
*/
#endif
