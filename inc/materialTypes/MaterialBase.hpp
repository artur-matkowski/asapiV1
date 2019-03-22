#ifndef H_materialBase
#define H_materialBase
#include "ComponentBase.hpp"
#include "Texture.hpp"
#include <vector>
#include <fstream>
#include <sstream>


class MaterialBase : public ComponentBase
{
public:
	ComponentType ComponentTypeID()
	{
		return MATERIAL;
	}


	virtual void Render() = 0;
};

GLuint LoadShaders(const char * vertex_file_path,const char * fragment_file_path);

#endif
