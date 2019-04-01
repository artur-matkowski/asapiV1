#include "TexturedMaterial.hpp"
#include "OgleSystems.hpp"

TexturedMaterial::TexturedMaterial(const char* assetPath)
{
	tex = OGLESYSTEMS::resourceManagerSystem.ObtainTexture(assetPath);
	
	height = (float)tex->GetHeight();
	width = (float)tex->GetWidth();
}
TexturedMaterial::~TexturedMaterial()
{
}


void TexturedMaterial::Render()
{

	m_shaderProgram->ResetShaderProgram();
	
	glEnable(GL_TEXTURE_2D);

	tex->BindTexture();

	glColor3f(m_opacity * m_maskColor.x, m_opacity * m_maskColor.y, m_opacity * m_maskColor.z);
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
