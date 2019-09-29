#ifndef H_TexturedShadedMaterial
#define H_TexturedShadedMaterial
#include "MaterialBase.hpp"


class TexturedShadedMaterial : public MaterialBase
{
	float f_blendValue = 1.0f;

	SharedPtr<Texture> texture;

	SharedPtr<Uniform<Texture, 1>> tex;
	SharedPtr<Uniform<float, 1>> blend;

	float height;
	float width;


	unsigned int VBO, VAO;

public:
	TexturedShadedMaterial(const char* texAPath);
	~TexturedShadedMaterial();

	void Init(GameObject & _go){ go = &_go; };

	virtual void Render();

	void SetBlendValue(const float& blendValue);

	void SetHeight(float height);
	void SetWidth(float width);

	float GetHeight();
	float GetWidth();

	float& GetBlendValueReference();
};

#endif
