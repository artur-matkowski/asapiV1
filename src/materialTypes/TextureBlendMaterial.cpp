#include "TextureBlendMaterial.hpp"
#include "OgleSystems.hpp"

TextureBlendMaterial::TextureBlendMaterial(const char* texAPath, const char* texBPath)
{
	m_shaderProgram = OGLESYSTEMS::resourceManagerSystem.ObtainShader("shaders/TextureBlend");

	texA = OGLESYSTEMS::resourceManagerSystem.ObtainTexture(texAPath);
	texB = OGLESYSTEMS::resourceManagerSystem.ObtainTexture(texBPath);

	//m_shaderProgram.LoadShaderProgram("shaders/TextureBlend");
/*
	std::string pathVert = OGLESYSTEMS::getPathToExeFolder() + std::string("shaders/TextureBlend.vert.glsl");
	std::string pathFrag = OGLESYSTEMS::getPathToExeFolder() + std::string("shaders/TextureBlend.frag.glsl");


	shaderID = LoadShaders(pathVert.c_str(), pathFrag.c_str());
	*/
}
TextureBlendMaterial::~TextureBlendMaterial()
{
}

void TextureBlendMaterial::SetBlendValue(const GLfloat& blendValue)
{
	this->blendValue = blendValue;
}

void TextureBlendMaterial::Render()
{
	float height = (float)texA->GetHeight();
	float width = (float)texA->GetWidth();

	//glUseProgram(shaderID);
	m_shaderProgram->UseShaderProgram();


	glUniform1f(glGetUniformLocation(m_shaderProgram->GetProgramID(), "blendValue"), this->blendValue);
	glUniform1f(glGetUniformLocation(m_shaderProgram->GetProgramID(), "opacity"), this->m_opacity);


    GLuint t1Location = glGetUniformLocation(m_shaderProgram->GetProgramID(), "texA");
    GLuint t2Location = glGetUniformLocation(m_shaderProgram->GetProgramID(), "texB");

    glUniform1i(t1Location, 0);
    glUniform1i(t2Location, 1);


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
