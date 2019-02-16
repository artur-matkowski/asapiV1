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

	void Init(GameObject & _go){ go = &_go; };

	virtual void Render();
};

#endif
