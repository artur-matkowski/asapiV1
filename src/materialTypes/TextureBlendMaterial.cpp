#include "TextureBlendMaterial.hpp"

TextureBlendMaterial::TextureBlendMaterial(const char* assetPath)
{
	tex = new Texture(assetPath);

	shaderID = LoadShaders("shaders/SimpleVertexShader.vert.glsl", "shaders/SimpleFragmentShader.frag.glsl");
}
TextureBlendMaterial::~TextureBlendMaterial()
{
	delete tex;
}


void TextureBlendMaterial::Render()
{
	float height = (float)tex->GetTexture().GetHeight();
	float width = (float)tex->GetTexture().GetWidth();


	GLint textureid = glGetUniformLocation(shaderID, "tex");
	glUniform1i(textureid, tex->GetTexture().GetTextureID());

	
	glUseProgram(shaderID);

	glEnable(GL_TEXTURE_2D);
	glActiveTexture(GL_TEXTURE0 + 0); // Texture unit 0
	tex->GetTexture().BindTexture();
	//glActiveTexture(GL_TEXTURE0 + 0); // Texture unit 0


	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, tex->GetMinSamplerMode());
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, tex->GetMagSamplerMode());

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
	glDisable(GL_TEXTURE_2D);


	glUseProgram(0);
}

void TextureBlendMaterial::SetMaskColor(const Vector3f & color)
{
	maskColor = color;
}