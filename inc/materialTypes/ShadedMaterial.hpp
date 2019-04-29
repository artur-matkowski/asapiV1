#ifndef H_ShadedMaterial
#define H_ShadedMaterial
#include <map>
#include "MaterialBase.hpp"
#include "SharedPtr.hpp"
#include "Shader.hpp"
#include "Uniform.hpp"

using std::map;

class ShadedMaterial: public MaterialBase
{
	SharedPtr<Shader> m_shaderProgram;
	Uniform* uniform = 0;

public:

};

#endif
