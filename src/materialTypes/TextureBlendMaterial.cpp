#include "TextureBlendMaterial.hpp"

TextureBlendMaterial::TextureBlendMaterial(const char* texAPath, const char* texBPath)
{
	texA = new Texture(texAPath);
	texB = new Texture(texBPath);

	shaderID = LoadShaders("shaders/TextureBlend.vert.glsl", "shaders/TextureBlend.frag.glsl");
}
TextureBlendMaterial::~TextureBlendMaterial()
{
	delete texA;
	delete texB;
}

void TextureBlendMaterial::SetBlendValue(const GLfloat& blendValue)
{
	this->blendValue = blendValue;
}

void TextureBlendMaterial::Render()
{
	float height = (float)texA->GetTexture().GetHeight();
	float width = (float)texA->GetTexture().GetWidth();


	//GLint textureid = glGetUniformLocation(shaderID, "texA");
	//glUniform1i(textureid, texA->GetTexture().GetTextureID());




	glUseProgram(shaderID);


	glUniform1f(glGetUniformLocation(shaderID, "blendValue"), this->blendValue);

	//glEnable(GL_TEXTURE_2D);

    GLuint t1Location = glGetUniformLocation(shaderID, "texA");
    GLuint t2Location = glGetUniformLocation(shaderID, "texB");

    glUniform1i(t1Location, 0);
    glUniform1i(t2Location, 1);


	glActiveTexture(GL_TEXTURE0);
	//glBindTexture(GL_TEXTURE_2D, texA->GetTexture().GetTextureID());
	texA->UseTexture();

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, texA->GetMinSamplerMode());
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, texA->GetMagSamplerMode());

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);



	glActiveTexture(GL_TEXTURE1);
	//glBindTexture(GL_TEXTURE_2D, texB->GetTexture().GetTextureID());
	texB->UseTexture();


	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, texA->GetMinSamplerMode());
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, texA->GetMagSamplerMode());

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	//glColor3f(maskColor.x, maskColor.y, maskColor.z);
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
	//glDisable(GL_TEXTURE_2D);


	glUseProgram(0);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, 0);
}

void TextureBlendMaterial::SetMaskColor(const Vector3f & color)
{
	maskColor = color;
}