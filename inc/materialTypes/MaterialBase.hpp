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
#include "Uniform.hpp"

class MaterialBase : public Component<MaterialBase>
{
protected:
	SharedPtr<Shader> m_shaderProgram;

	glm::mat4* modelView_matrix = 0;
public:
	MaterialBase(){};
	MaterialBase(SharedPtr<Shader> shaderProgram);
	
	ComponentType ComponentTypeID()
	{
		return MATERIAL;
	}

	virtual void Init(GameObject & _go){ go = &_go; };


	virtual void Render() = 0;


	void SetModelViewMatrix(glm::mat4* m);
};


#endif
