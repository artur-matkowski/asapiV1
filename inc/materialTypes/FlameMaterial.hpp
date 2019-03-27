#ifndef H_FlameMaterial
#define H_FlameMaterial
#include "MaterialBase.hpp"
#include "Texture.hpp"
#include "Types.hpp"


class FlameMaterial : public MaterialBase
{
	GLuint shaderID;
	ShaderManager m_shaderProgram;

	float time = 0.0;
	GLfloat resolution[2];


public:
	FlameMaterial();
	~FlameMaterial();

	void Init(GameObject & _go){ go = &_go; };

	virtual void Render();

	void Update(float deltaTime);
};

#endif
