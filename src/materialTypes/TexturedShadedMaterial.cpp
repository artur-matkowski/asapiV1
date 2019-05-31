#include "TexturedShadedMaterial.hpp"
#include "OgleSystems.hpp"

TexturedShadedMaterial::TexturedShadedMaterial(const char* texAPath)
{
	m_shaderProgram = OGLESYSTEMS::resourceManagerSystem.ObtainShader("Textured");

	texA = OGLESYSTEMS::resourceManagerSystem.ObtainTexture(texAPath);

	height = (float)texA->GetHeight();
	width = (float)texA->GetWidth();
}
TexturedShadedMaterial::~TexturedShadedMaterial()
{
}

void TexturedShadedMaterial::SetBlendValue(const GLfloat& blendValue)
{
	this->blendValue = blendValue;
}

void TexturedShadedMaterial::Render()
{
	
	glPushMatrix();
	glLoadMatrixf((float*)modelView_matrix);


	m_shaderProgram->UseShaderProgram();


	glUniform1f(glGetUniformLocation(m_shaderProgram->GetProgramID(), "blendValue"), this->blendValue);


    GLuint t1Location = glGetUniformLocation(m_shaderProgram->GetProgramID(), "texA");

    glUniform1i(t1Location, 0);


	texA->BindTexture();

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

	glBindTexture(GL_TEXTURE_2D, 0);
	glPopMatrix(); 
}


void TexturedShadedMaterial::SetHeight(float _height)
{
	height = _height;
}
void TexturedShadedMaterial::SetWidth(float _width)
{
	width = _width;
}

float TexturedShadedMaterial::GetHeight()
{
	return height;
}
float TexturedShadedMaterial::GetWidth()
{
	return width;
}


float& TexturedShadedMaterial::GetBlendValueReference()
{
	return blendValue;
}