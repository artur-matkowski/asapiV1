#ifndef H_materialBase
#define H_materialBase
#include "ComponentBase.hpp"

class MaterialBase : public ComponentBase
{
public:
	ComponentType ComponentTypeID()
	{
		return MATERIAL;
	}


	virtual void Render() = 0;
};

#endif
