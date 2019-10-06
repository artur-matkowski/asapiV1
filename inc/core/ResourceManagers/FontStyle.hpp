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
};


class FontStyle
{
	SharedPtr<Texture> texture;

	SharedPtr<Uniform<Texture, 1>> tex;
	SharedPtr<Uniform<float, 1>> blend;
	SharedPtr<Uniform<float, 1>> OffsetX;


	std::map<GLchar, Character> Characters;

public:
	FontStyle(const string& path, int size);

	Character* ObtainCharacterData(GLchar);
};

#endif