#ifndef H_SlimakMaterial
#define H_SlimakMaterial
#include "MaterialBase.hpp"
#include "SharedPtr.hpp"
#include "Texture.hpp"
#include "Types.hpp"


class SlimakMaterial : public MaterialBase
{
	float height = 30.0f;
	float width = 90.0f;


	SharedPtr<Uniform<Vector3f, 1>> color;
	SharedPtr<Uniform<float, 1>> state;

	Vector3f newColor;
	float newState;


public:
	SlimakMaterial();
	~SlimakMaterial();

	void Init(GameObject & _go){ go = &_go; };

	virtual void Render();

	void SetColor(const Vector3f& color);
	void SetState(const float& state);
};

#endif
