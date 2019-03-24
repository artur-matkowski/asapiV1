#ifndef H_materialBase
#define H_materialBase
#include "ComponentBase.hpp"
#include "Texture.hpp"
#include <vector>
#include <fstream>
#include <sstream>
#include "ShaderManager.hpp"

class MaterialBase : public ComponentBase
{
protected:
	ShaderManager m_shaderProgram;
public:
	ComponentType ComponentTypeID()
	{
		return MATERIAL;
	}


	virtual void Render() = 0;
};


#endif
