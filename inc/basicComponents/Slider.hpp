#ifndef H_SLIDER
#define H_SLIDER
#include "GameObject.hpp"
#include "OgleSystems.hpp"
#include "Types.hpp"
#include <mutex>

using std::mutex;


typedef void (*OnChangeValueFunc)(float state);

class Slider: public ComponentBase
{
protected:
	float state = 0.0f;
	float targetState = 0.0f;

	GameObject* knob;

	TexturedMaterial* mat;

	Vector2f m_start;
	Vector2f m_stop;

	OnChangeValueFunc OnChangeValue = 0;
	bool isdirty = false;
	//bool isDragRegistered = false;

	mutex mut;

public:
	ComponentType ComponentTypeID()
	{
		return SLIDER;
	}

	void OnAttach(GameObject &);
	Slider(Vector2f span);

	void Update(float deltaTime);

	static void OnMouseClicked(OGLESYSTEMS::EVENT::EVENTDATABASE * , void* );
	static void OnMouseDragged(OGLESYSTEMS::EVENT::EVENTDATABASE * , void* );


	void SetOnChangeValueFunc(OnChangeValueFunc func);
	void SetState_ThSafe(float state);
	float GetState_ThSafe();
};

#endif