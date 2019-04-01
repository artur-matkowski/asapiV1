#include "TextMaterial.hpp"
#include "OgleSystems.hpp"

#include <stdarg.h> 

void Text::setFont(const char * path, int size)

{
	string fullPath = OGLESYSTEMS::getPathToExeFolder() + string(path);
	//our_font = new freetype::font_data(fullPath.c_str(), size);

	our_font = OGLESYSTEMS::resourceManagerSystem.ObtainFontData(fullPath, size);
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



void TextDS::setFontDS(const char * path, int size)
{
	string fullPath = OGLESYSTEMS::getPathToExeFolder() + string(path);
	//our_fontDS = new freetype::font_data(fullPath.c_str(), size);

	our_fontDS = OGLESYSTEMS::resourceManagerSystem.ObtainFontData(fullPath, size);
}