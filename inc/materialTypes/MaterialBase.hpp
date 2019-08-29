#ifndef H_materialBase
#define H_materialBase
#include "ComponentBase.hpp"
#include "Texture.hpp"
#include <vector>
#include <fstream>
#include <sstream>
#include "SharedPtr.hpp"
#include "Shader.hpp"
#include "Types.hpp"

class MaterialBase : public Component<MaterialBase>
{
protected:
	SharedPtr<Shader> m_shaderProgram;
	Vector3f m_maskColor = Vector3f(1.0, 1.0, 1.0);
	float m_opacity = 1.0f;

	glm::mat4* modelView_matrix = 0;
public:
	ComponentType ComponentTypeID()
	{
		return MATERIAL;
	}

	virtual void Init(GameObject & _go){ go = &_go; };


	virtual void Render() = 0;

	void setMaskColor(const Vector3f& );
	void setOpacity(const float &);
	float GetOpacity();

	void SetModelViewMatrix(glm::mat4* m);
};


#endif
