#include "ShadedMaterial.hpp"
#include <vector>
#include <fstream>
#include <sstream>
#include "OgleSystems.hpp"
#include "OpenGL.hpp"

ShadedMaterial::ShadedMaterial()
{
	m_shaderProgram = OGLESYSTEMS::resourceManagerSystem.ObtainShader("shaders/slimak");

	color[0] = 0.74;
	color[1] = 0.84;
	color[2] = 1.0;
}
ShadedMaterial::~ShadedMaterial()
{

}


void ShadedMaterial::Render()
{
	float height = 30;
	float width = 90;

	m_shaderProgram->UseShaderProgram();

	glUniform1f(glGetUniformLocation(m_shaderProgram->GetProgramID(), "state"), this->state);
	glUniform3fv(glGetUniformLocation(m_shaderProgram->GetProgramID(), "color"), 1, this->color);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glColor3f(m_opacity * m_maskColor.x, m_opacity * m_maskColor.y, m_opacity * m_maskColor.z);
	glBegin(GL_QUADS);

	glNormal3f(0.0, 0.0, 1.0);

	glTexCoord2f(0.0, 1.0);
	glVertex2f(0.0, 0.0);

	glTexCoord2f(1.0, 1.0);
	glVertex2f(width, 0.0);

	glTexCoord2f(1.0, 0.0);
	glVertex2f(width, height);

	glTexCoord2f(0.0, 0.0);
	glVertex2f(0.0, height);


	glEnd();

	glDisable(GL_BLEND);
	m_shaderProgram->ResetShaderProgram();
}

void ShadedMaterial::setColor(Vector3f color)
{
	color[0] = color.x;
	color[1] = color.y;
	color[2] = color.z;
}