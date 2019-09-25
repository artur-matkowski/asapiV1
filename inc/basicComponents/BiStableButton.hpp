#ifndef H_BiStableButton
#define H_BiStableButton
#include "GameObject.hpp"
#include "Event.hpp"
/*
class BiStableButtonClickedEventData: public EVENTDATABASE
{
public:
	bool newState;

	virtual int sizeofMe()
	{
		return sizeof(BiStableButtonClickedEventData);
	}
};


class BiStableButton: public Component<BiStableButton>
{
	Event onMouseClicked;

	float width = -1.0f;
	float height = -1.0f;

	bool currentState = false;

	static void OnGlobalMouseClicked(EVENTDATABASE * , void* );
public:

	BiStableButton(float width, float height);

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
