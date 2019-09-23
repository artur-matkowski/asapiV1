#include "MaterialBase.hpp"


MaterialBase::MaterialBase(SharedPtr<Shader> shaderProgram)
	:m_shaderProgram(shaderProgram)
{

}
void MaterialBase::SetModelViewMatrix(glm::mat4* m)
{
	modelView_matrix = m;
}