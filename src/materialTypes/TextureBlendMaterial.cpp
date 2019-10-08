#include "TextureBlendMaterial.hpp"
#include "OgleSystems.hpp"

TextureBlendMaterial::TextureBlendMaterial(const char* texAPath, const char* texBPath)
{

	m_shaderProgram = OGLESYSTEMS::resourceManagerSystem.ObtainShader("TextureBlend");
	m_shaderProgram->UseShaderProgram();

	textureA = OGLESYSTEMS::resourceManagerSystem.ObtainTexture(texAPath);
	textureB = OGLESYSTEMS::resourceManagerSystem.ObtainTexture(texBPath);

	texA = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<Texture, 1>(m_shaderProgram->GetProgramID(), "texA", "TextureBlend");
	texA->SetUniform( textureA, 0);

	texB = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<Texture, 1>(m_shaderProgram->GetProgramID(), "texB", "TextureBlend");
	texB->SetUniform( textureB, 1);


	opacity = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 1>(m_shaderProgram->GetProgramID(), "opacity", "TextureBlend");
	blendValue = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 1>(m_shaderProgram->GetProgramID(), "blendValue", "TextureBlend");


	height = (float)texA->GetTexture()->GetHeight();
	width = (float)texA->GetTexture()->GetWidth();

}
TextureBlendMaterial::~TextureBlendMaterial()
{
}

void TextureBlendMaterial::SetBlendValue(const GLfloat& val)
{
	f_blendValue = val;
}

void TextureBlendMaterial::SetOpacity(const GLfloat& val)
{
	f_opacity = val;
}

void TextureBlendMaterial::Render()
{
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glLoadMatrixf((float*)modelView_matrix);
	
	m_shaderProgram->UseShaderProgram();

	texA->SetUniform( textureA, 0);
	texB->SetUniform( textureB, 1);
	blendValue->SetUniform(f_blendValue);
	opacity->SetUniform(f_opacity);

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
