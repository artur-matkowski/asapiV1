#ifndef H_SLIDER
#define H_SLIDER
#include "GameObject.hpp"
#include "OgleSystems.hpp"
#include "Types.hpp"

class Slider: public ComponentBase
{
protected:
	float state = 0.0f;

	GameObject* knob;

	TexturedMaterial* mat;

	Vector2f m_start;
	Vector2f m_stop;
public:
	ComponentType ComponentTypeID()
	{
		return SLIDER;
	}

	void Init(GameObject &);
	Slider(Vector2f start, Vector2f stop);

	void Update(float deltaTime);

	void SetSlider(float val);

	static void OnMouseClicked(OGLESYSTEMS::EVENT::EVENTDATABASE * , void* );
};

#endif