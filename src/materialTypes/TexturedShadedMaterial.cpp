#include "TexturedShadedMaterial.hpp"
#include "OgleSystems.hpp"

TexturedShadedMaterial::TexturedShadedMaterial(const char* texAPath)
	//:MaterialBase( )
{
	m_shaderProgram =  OGLESYSTEMS::resourceManagerSystem.ObtainShader("Textured");

	texture = OGLESYSTEMS::resourceManagerSystem.ObtainTexture(texAPath);

	tex = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<Texture, 1>(m_shaderProgram->GetProgramID(), "texA");
	tex->SetUniform( texture, 0);
	blend = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 1>(m_shaderProgram->GetProgramID(), "blendValue" );

	height = (float)tex->GetTexture()->GetHeight();
	width = (float)tex->GetTexture()->GetWidth();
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
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	
	glLoadMatrixf((float*)modelView_matrix);

	m_shaderProgram->UseShaderProgram();


	//glUniform1f(glGetUniformLocation(m_shaderProgram->GetProgramID(), "blendValue"), this->blendValue);
	blend->SetUniform(1.0f);

/*
    GLuint t1Location = glGetUniformLocation(m_shaderProgram->GetProgramID(), "texA");

    glUniform1i(t1Location, 0);


	texA->BindTexture();
*/
	tex->SetUniform( texture, 0);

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