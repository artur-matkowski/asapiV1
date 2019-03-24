#ifndef H_TextureBlendMaterial
#define H_TextureBlendMaterial
#include "MaterialBase.hpp"
#include "Texture.hpp"
#include "Types.hpp"


class TextureBlendMaterial : public MaterialBase
{
	Texture* texA = 0;
	Texture* texB = 0;
	GLuint shaderID;
	GLfloat blendValue = 0.5;


public:
	TextureBlendMaterial(const char* texAPath, const char* texBPath);
	~TextureBlendMaterial();

	void Init(GameObject & _go){ go = &_go; };

	virtual void Render();

	void SetBlendValue(const GLfloat& blendValue);
};

#endif
