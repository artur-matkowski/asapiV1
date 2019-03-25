#ifndef H_TexturedMaterial
#define H_TexturedMaterial
#include "MaterialBase.hpp"
#include "Texture.hpp"
#include "Types.hpp"


class TexturedMaterial : public MaterialBase
{
	Texture* tex = 0;
	Vector3f maskColor = Vector3f(1.0, 1.0, 1.0);

	float height;
	float width;

public:
	TexturedMaterial(const char* assetPath);
	~TexturedMaterial();

	void Init(GameObject & _go){ go = &_go; };

	virtual void Render();

	void SetMaskColor(const Vector3f &);


	int GetWidth()
	{
		return width;
	}
	int GetHeight()
	{
		return height;
	}
};

#endif
