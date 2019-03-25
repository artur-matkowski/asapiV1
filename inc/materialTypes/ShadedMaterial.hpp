#ifndef H_ShadedMaterial
#define H_ShadedMaterial
#include "MaterialBase.hpp"
#include "Texture.hpp"
#include "Types.hpp"


class ShadedMaterial : public MaterialBase
{
	GLuint shaderID;
	ShaderManager m_shaderProgram;

	float state = 0.5;
	//Vector3f color = Vector3f(1.0, 0.0, 1.0);
	GLfloat color[3];


public:
	ShadedMaterial();
	~ShadedMaterial();

	void Init(GameObject & _go){ go = &_go; };

	virtual void Render();

	void setState(float val)
	{
		state = val;
	}

	void setColor(Vector3f color);
};

#endif
