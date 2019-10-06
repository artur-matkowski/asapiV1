#ifndef H_TEXTV2
#define H_TEXTV2
#include <mutex>
#include "MaterialBase.hpp"
#include "FontData.hpp"
//Using the STL exception library increases the
//chances that someone else using our code will corretly
//catch any exceptions that we throw.
#include <stdexcept>


using std::mutex;

/// Holds all state information relevant to a character as loaded using FreeType
struct Character2 {
    GLuint TextureID;   // ID handle of the glyph texture
    glm::ivec2 Size;    // Size of glyph
    glm::ivec2 Bearing;  // Offset from baseline to left/top of glyph
    GLuint Advance;    // Horizontal offset to advance to next glyph
	GLuint VAO, VBO;
};

class TextV2 : public MaterialBase
{
	SharedPtr<Texture> texture;

	SharedPtr<Uniform<Texture, 1>> tex;
	SharedPtr<Uniform<float, 1>> blend;
	SharedPtr<Uniform<float, 1>> OffsetX;
	SharedPtr<Uniform<float, 16>> og_ModelViewMatrix;
	SharedPtr<Uniform<float, 16>> og_ProjectionMatrix;


	std::map<GLchar, Character2> Characters;
protected:
	Vector3f 				color;

	Vector2f				offset;
	Vector2f				alignmentOffset;
	Vector2f 				cachedOffset;

	SharedPtr<font_data> 	our_font;
	char 					text[256];



	mutex mut;

	float textWidthPx;

	float f_blendValue = 1.0f;


	void RenderText(GLuint shaderId, std::string text, GLfloat x, GLfloat y, GLfloat scale, glm::vec3 color);

public:
	TextV2()
	{
		color = Vector3f(1.0, 1.0, 1.0);
		offset = Vector2f(0.0, 0.0);
		cachedOffset = Vector2f(0.0, 0.0);
		alignmentOffset = Vector2f(0.0, 0.0);
	}

	void Init(GameObject & _go)
	{
		go = &_go;
	};


	void setFont(const char * path, int size);
	void setOffset(const Vector2f & _offset)
	{
		offset = _offset;
		cachedOffset = offset + alignmentOffset;
	}
	void setColor(const Vector3f & _color)
	{
		color = _color;
	}	

	void setText_ThSafe(const char * fmt, ...);


	void OnAwake();

	void Update(float deltaTime){};

	virtual void Render();

	float GetTextWidth()
	{
		return textWidthPx;
	}


	void SetBlendValue(float blend);
};


#endif