#ifndef H_TextureBlendMaterial
#define H_TextureBlendMaterial
#include "MaterialBase.hpp"
#include "Texture.hpp"
#include "Types.hpp"


class TextureBlendMaterial : public MaterialBase
{
	Texture* tex = 0;
	Vector3f maskColor = Vector3f(1.0, 1.0, 1.0);
	GLuint shaderID;

public:
	TextureBlendMaterial(const char* assetPath);
	~TextureBlendMaterial();

	void Init(GameObject & _go){ go = &_go; };

	virtual void Render();

	void SetMaskColor(const Vector3f &);
};

#endif
