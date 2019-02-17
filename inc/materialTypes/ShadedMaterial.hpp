#ifndef H_ShadedMaterial
#define H_ShadedMaterial
#include "MaterialBase.hpp"
#include "Texture.hpp"
#include "Types.hpp"


class ShadedMaterial : public MaterialBase
{
	Texture* tex = 0;
	Vector3f maskColor = Vector3f(1.0, 1.0, 1.0);

	GLuint shaderID;

public:
	ShadedMaterial(const char* assetPath);
	~ShadedMaterial();

	void Init(GameObject & _go){ go = &_go; };

	virtual void Render();

	void SetMaskColor(const Vector3f &);
};

GLuint LoadShaders(const char * vertex_file_path,const char * fragment_file_path);

#endif
