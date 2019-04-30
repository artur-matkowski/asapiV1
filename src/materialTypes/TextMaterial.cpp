#include "TextMaterial.hpp"
#include "OgleSystems.hpp"

#include <stdarg.h> 

void Text::setFont(const char * path, int size)
{
	our_font = OGLESYSTEMS::resourceManagerSystem.ObtainFontData(path, size);
}
void Text::setText_ThSafe(const char * fmt, ...)
{
	mut.lock();
	bzero(text, 256);

	va_list		ap;										// Pointer To List Of Arguments

	va_start(ap, fmt);									// Parses The String For Variables
    vsprintf(text, fmt, ap);						// And Converts Symbols To Actual Numbers
	va_end(ap);											// Results Are Stored In Text

	mut.unlock();
}


void Text::OnAwake()
{

	switch(alignmentType)
	{
		case AlignLeft:
			alignmentOffset = Vector2f(0.0f, 0.0f);
			break;
		case AlignCenter:
			alignmentOffset = Vector2f(-textWidthPx * 0.5f, 0.0f);
			break;
		case AlignRight:
			alignmentOffset = Vector2f(-textWidthPx, 0.0f);
			break;
	}

	cachedOffset = offset + alignmentOffset;

	//LOG_DEBUG("TEXT_MATERIAL OnAwake: %f %s", textWidthPx, go->getName().c_str());
}


void Text::Render()
{
	m_shaderProgram->ResetShaderProgram();

	glPushMatrix();
	glScalef(1.0, -1.0, 1.0);	
	
	glColor4f(color.x, color.y, color.z, m_opacity);
	//glColor4f(m_maskColor.x, m_maskColor.y, m_maskColor.z, m_opacity);
	mut.lock();
	textWidthPx = print(*our_font, cachedOffset.x, cachedOffset.y, text);
	mut.unlock();
	glPopMatrix();
	//LOG_DEBUG("TEXT_MATERIAL Render: %f %s", textWidthPx, go->getName().c_str());
};


void TextDS::setFontDS(const char * path, int size)
{
	our_fontDS = OGLESYSTEMS::resourceManagerSystem.ObtainFontData(path, size);
}