#ifndef H_TextureBlendMaterial
#define H_TextureBlendMaterial
#include "MaterialBase.hpp"
#include "SharedPtr.hpp"
#include "Texture.hpp"
#include "Types.hpp"


class TextureBlendMaterial : public MaterialBase
{
	float height;
	float width;

public:
	/*
	SharedPtr<Texture> texA;
	SharedPtr<Texture> texB;
	Uniform<float,1> opacity;
	Uniform<float,1> blendValue;
*/

	SharedPtr<Texture> textureA;
	SharedPtr<Texture> textureB;

	SharedPtr<Uniform<Texture, 1>> texA;
	SharedPtr<Uniform<Texture, 1>> texB;
	SharedPtr<Uniform<float, 1>> opacity;
	SharedPtr<Uniform<float, 1>> blendValue;


public:
	TextureBlendMaterial(const char* texAPath, const char* texBPath);
	~TextureBlendMaterial();

	void Init(GameObject & _go){ go = &_go; };

	virtual void Render();

	void SetBlendValue(const GLfloat& blendValue);
};

#endif
