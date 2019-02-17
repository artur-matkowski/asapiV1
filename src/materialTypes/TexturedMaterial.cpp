#include "TexturedMaterial.hpp"

TexturedMaterial::TexturedMaterial(const char* assetPath)
{
	tex = new Texture(assetPath);
}
TexturedMaterial::~TexturedMaterial()
{
	delete tex;
}


void TexturedMaterial::Render()
{
	float height = (float)tex->GetTexture().GetHeight();
	float width = (float)tex->GetTexture().GetWidth();

	glEnable(GL_TEXTURE_2D);

	tex->GetTexture().BindTexture();

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, tex->GetMinSamplerMode());
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, tex->GetMagSamplerMode());

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glColor3f(maskColor.x, maskColor.y, maskColor.z);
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


}

void TexturedMaterial::SetMaskColor(const Vector3f & color)
{
	maskColor = color;
}