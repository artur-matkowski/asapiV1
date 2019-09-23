#include "TextureBlendMaterial.hpp"
#include "OgleSystems.hpp"
/*
TextureBlendMaterial::TextureBlendMaterial(const char* texAPath, const char* texBPath)
{
	m_shaderProgram = OGLESYSTEMS::resourceManagerSystem.ObtainShader("TextureBlend");

	texA = OGLESYSTEMS::resourceManagerSystem.ObtainTexture(texAPath);
	texB = OGLESYSTEMS::resourceManagerSystem.ObtainTexture(texBPath);

	height = (float)texA->GetHeight();
	width = (float)texA->GetWidth();
}
TextureBlendMaterial::~TextureBlendMaterial()
{
}

void TextureBlendMaterial::SetBlendValue(const GLfloat& blendValue)
{
	this->blendValue.SetUniform(blendValue, 0);
}

void TextureBlendMaterial::Render()
{
	glLoadMatrixf((float*)modelView_matrix);
	
	m_shaderProgram->UseShaderProgram();


	glUniform1f(glGetUniformLocation(m_shaderProgram->GetProgramID(), "blendValue"), this->blendValue);
	glUniform1f(glGetUniformLocation(m_shaderProgram->GetProgramID(), "opacity"), this->m_opacity);


    //GLuint t1Location = glGetUniformLocation(m_shaderProgram->GetProgramID(), "texA");
    //GLuint t2Location = glGetUniformLocation(m_shaderProgram->GetProgramID(), "texB");

    glUniform1i(glGetUniformLocation(m_shaderProgram->GetProgramID(), "texA"), 0);
    glUniform1i(glGetUniformLocation(m_shaderProgram->GetProgramID(), "texB"), 1);


	glActiveTexture(GL_TEXTURE0);
	texA->BindTexture();

	glActiveTexture(GL_TEXTURE1);
	texB->BindTexture();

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
*/