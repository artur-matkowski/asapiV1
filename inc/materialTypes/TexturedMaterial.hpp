#ifndef H_TexturedMaterial
#define H_TexturedMaterial
#include "MaterialBase.hpp"
#include "Texture.hpp"
#include "Types.hpp"


class TexturedMaterial : public MaterialBase
{
	Texture* tex = 0;
public:
	TexturedMaterial(const char* assetPath);
	~TexturedMaterial();


	virtual void Render();
};

#endif
