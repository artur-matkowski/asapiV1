#ifndef H_TexturedStreamedMaterial
#define H_TexturedStreamedMaterial
#include "MaterialBase.hpp"
#include "TextureStream.hpp"

class TexturedStreamedMaterial : public MaterialBase
{
	float f_blendValue = 1.0f;

	SharedPtr<TextureStream> texture;

	SharedPtr<Uniform<TextureStream, 1>> tex;
	SharedPtr<Uniform<float, 1>> blend;

	float height;
	float width;


	unsigned int VBO, VAO;

public:
	TexturedStreamedMaterial(const int port, const float width, const float height);
	~TexturedStreamedMaterial();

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
