#ifndef H_TexturedShadedMaterial
#define H_TexturedShadedMaterial
#include "MaterialBase.hpp"
#include "SharedPtr.hpp"
#include "Texture.hpp"
#include "Types.hpp"


class TexturedShadedMaterial : public MaterialBase
{
	SharedPtr<Texture> texA;
	float blendValue = 1.0;

	float height;
	float width;


public:
	TexturedShadedMaterial(const char* texAPath);
	~TexturedShadedMaterial();

	void Init(GameObject & _go){ go = &_go; };

	virtual void Render();

	void SetBlendValue(const GLfloat& blendValue);

	void SetHeight(float height);
	void SetWidth(float width);

	float GetHeight();
	float GetWidth();

	float& GetBlendValueReference();
};

#endif
