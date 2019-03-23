#include "TextureBlendMaterial.hpp"
#include "OgleSystems.hpp"

TextureBlendMaterial::TextureBlendMaterial(const char* texAPath, const char* texBPath)
{
	texA = new Texture(texAPath);
	texB = new Texture(texBPath);

	std::string pathVert = OGLESYSTEMS::getPathToExeFolder() + std::string("shaders/TextureBlend.vert.glsl");
	std::string pathFrag = OGLESYSTEMS::getPathToExeFolder() + std::string("shaders/TextureBlend.frag.glsl");


	shaderID = LoadShaders(pathVert.c_str(), pathFrag.c_str());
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

	glUseProgram(shaderID);


	glUniform1f(glGetUniformLocation(shaderID, "blendValue"), this->blendValue);


    GLuint t1Location = glGetUniformLocation(shaderID, "texA");
    GLuint t2Location = glGetUniformLocation(shaderID, "texB");

    glUniform1i(t1Location, 0);
    glUniform1i(t2Location, 1);


	glActiveTexture(GL_TEXTURE0);
	texA->UseTexture();

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, texA->GetMinSamplerMode());
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, texA->GetMagSamplerMode());

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


	glActiveTexture(GL_TEXTURE1);
	texB->UseTexture();


	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, texA->GetMinSamplerMode());
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, texA->GetMagSamplerMode());

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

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


	glUseProgram(0);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, 0);
}
