#include "SlimakMaterial.hpp"
#include "OgleSystems.hpp"

SlimakMaterial::SlimakMaterial()
{
	m_shaderProgram = OGLESYSTEMS::resourceManagerSystem.ObtainShader("slimak");
	m_shaderProgram->UseShaderProgram();

	color = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<Vector3f, 1>(m_shaderProgram->GetProgramID(), "color", "slimak");
	state = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 1>(m_shaderProgram->GetProgramID(), "state", "slimak");

	//color->SetUniform(Vector3f(0.05f, 0.47f, 0.65f));
	//state->SetUniform(0.5f);
}
SlimakMaterial::~SlimakMaterial()
{
}

void SlimakMaterial::SetColor(const Vector3f& color)
{
	//this->color->SetUniform(color);
	newColor = color;
}
void SlimakMaterial::SetState(const float& state)
{
	//this->state->SetUniform(state);
	newState = state;
}

void SlimakMaterial::Render()
{
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glLoadMatrixf((float*)modelView_matrix);
	
	m_shaderProgram->UseShaderProgram();
	color->SetUniform(newColor);
	state->SetUniform(newState);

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


	//glUseProgram(0);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, 0);
}
