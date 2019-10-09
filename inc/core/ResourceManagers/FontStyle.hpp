#ifndef H_FONTSTYLE
#define H_FONTSTYLE
#include "MaterialBase.hpp"


/// Holds all state information relevant to a character as loaded using FreeType
struct Character {
    GLuint TextureID;   // ID handle of the glyph texture
    glm::ivec2 Size;    // Size of glyph
    glm::ivec2 Bearing;  // Offset from baseline to left/top of glyph
    GLuint Advance;    // Horizontal offset to advance to next glyph
	GLuint VAO, VBO;
	char actualCharacter;
};


class FontStyle
{
public:
	SharedPtr<Texture> texture;


	std::map<GLchar, Character> Characters;

	FontStyle(const string& path, int size);

	Character* ObtainCharacterData(GLchar);
};

#endif