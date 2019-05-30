#include "MaterialBase.hpp"

void MaterialBase::setMaskColor(const Vector3f& maskColor)
{
	m_maskColor = maskColor;
}
void MaterialBase::setOpacity(const float & opacity)
{
	m_opacity = opacity;
}
float MaterialBase::GetOpacity()
{
	return m_opacity;
}

void MaterialBase::SetModelViewMatrix(glm::mat4* m)
{
	modelView_matrix = m;
}