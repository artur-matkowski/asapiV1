#ifndef H_TOGGLE
#define H_TOGGLE
#include "GameObject.hpp"
#include "morph.hpp"
#include "OgleSystems.hpp"
#include "TextureBlendMaterial.hpp"
#include <mutex>

using std::mutex;

typedef void (*OnFlipFunc)(bool state);

class Toggle: public ComponentBase
{
	bool isOn = true, isMorphing = false;
	float transition = 0.0f;

	TextureBlendMaterial* mat;
	GameObject* knob;

	OnFlipFunc onFlip = 0;

	mutex mut;

public:
	ComponentType ComponentTypeID()
	{
		return TOGGLE;
	}

	void OnAttach(GameObject &);

	void Update(float deltaTime);

	static void OnMouseClicked(OGLESYSTEMS::EVENT::EVENTDATABASE * , void* );

	void SetOnFlipFunc(OnFlipFunc func);
	void SetState_ThSafe(bool state);
	bool GetState_ThSafe();
};

#endif