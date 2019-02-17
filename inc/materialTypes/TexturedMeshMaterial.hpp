#ifndef H_TexturedMeshMaterial
#define H_TexturedMeshMaterial
#include "MaterialBase.hpp"
#include "Texture.hpp"
#include "Mesh.hpp"

class TexturedMeshMaterial : public MaterialBase
{
	Texture* tex = 0;
	Mesh* mesh = 0;
	Vector3f maskColor = Vector3f(1.0, 1.0, 1.0);
public:
	TexturedMeshMaterial(const char * assetPath, Mesh* mesh);
	~TexturedMeshMaterial();

	void Init(GameObject & _go);

	virtual void Render();

	void SetMaskColor(const Vector3f &);
};

#endif
