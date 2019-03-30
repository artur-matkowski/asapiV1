#ifndef H_TexturedMaterial
#define H_TexturedMaterial
#include "MaterialBase.hpp"
#include "Texture.hpp"
#include "Types.hpp"


class TexturedMaterial : public MaterialBase
{
	Texture* tex = 0;

	float height;
	float width;

public:
	TexturedMaterial(const char* assetPath);
	~TexturedMaterial();

	void Init(GameObject & _go){ go = &_go; };

	virtual void Render();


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
