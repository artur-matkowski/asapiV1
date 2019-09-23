#ifndef H_TextureBlendMaterial
#define H_TextureBlendMaterial
#include "MaterialBase.hpp"
#include "SharedPtr.hpp"
#include "Texture.hpp"
#include "Types.hpp"

/*
class TextureBlendMaterial : public MaterialBase
{
	float height;
	float width;

public:
	SharedPtr<Texture> texA;
	SharedPtr<Texture> texB;
	//GLfloat blendValue = 0.5;
	Uniform<float,1> opacity;
	Uniform<float,1> blendValue;


public:
	TextureBlendMaterial(const char* texAPath, const char* texBPath);
	~TextureBlendMaterial();

	void Init(GameObject & _go){ go = &_go; };

	virtual void Render();

	void SetBlendValue(const GLfloat& blendValue);
};
*/
#endif
