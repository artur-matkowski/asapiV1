#ifndef H_TEXT
#define H_TEXT
#include "GameObject.hpp"
#include "OgleSystems.hpp"

//FreeType Headers
#include <ft2build.h>
#include <freetype/freetype.h>
#include <freetype/ftglyph.h>
#include <freetype/ftoutln.h>
#include <freetype/fttrigon.h>

//OpenGL Headers 
#include <GL/gl.h>
#include <GL/glu.h>

//Some STL headers
#include <vector>
#include <string>

//Using the STL exception library increases the
//chances that someone else using our code will corretly
//catch any exceptions that we throw.
#include <stdexcept>


///Wrap everything in a namespace, that we can use common
///function names like "print" without worrying about
///overlapping with anyone else's code.
namespace freetype {

//Inside of this namespace, give ourselves the ability
//to write just "vector" instead of "std::vector"
using std::vector;

//Ditto for string.
using std::string;

//This holds all of the information related to any
//freetype font that we want to create.  
struct font_data {
	float h;			///< Holds the height of the font.
	GLuint * textures;	///< Holds the texture id's 
	GLuint list_base;	///< Holds the first display list id

	//The init function will create a font of
	//of the height h from the file fname.
	void init(const char * fname, unsigned int h);

	//Free all the resources assosiated with the font.
	void clean();
};

//The flagship function of the library - this thing will print
//out text at window coordinates x,y, using the font ft_font.
//The current modelview matrix will also be applied to the text. 
void print(const font_data &ft_font, float x, float y, const char *fmt, ...) ;

}

class Text : public ComponentBase
{
protected:
	Vector3f 				color;
	Vector2f				offset;
	freetype::font_data 	our_font;
	char 					text[256];

public:
	Text()
	{
		color = Vector3f(1.0, 1.0, 1.0);
		offset = Vector2f(0.0, 0.0);
	}

	ComponentType ComponentTypeID()
	{
		return TEXT;
	}

	void Init(GameObject & _go)
	{
		go = &_go;
	};


	void setFont(const char * path, int size)
	{
    	our_font.init(path, size);
	}
	void setOffset(const Vector2f & _offset)
	{
		offset = _offset;
	}
	void setColor(const Vector3f & _color)
	{
		color = _color;
	}

	void setText(const char * fmt, ...)
	{
		bzero(text, 256);

		va_list		ap;										// Pointer To List Of Arguments

		if (fmt == NULL)									// If There's No Text
			*text=0;											// Do Nothing

		else {
		va_start(ap, fmt);									// Parses The String For Variables
		    vsprintf(text, fmt, ap);						// And Converts Symbols To Actual Numbers
		va_end(ap);											// Results Are Stored In Text
		}
	}



	void Update(float deltaTime){};

	virtual void Render()
	{
		glScalef(1.0, -1.0, 1.0);	
		
		glColor3f(color.x, color.y, color.z);
		freetype::print(our_font, offset.x, offset.y, text);
	};
};

class TextDS : public Text
{
protected:
	Vector3f 				colorDS;
	Vector2f				offsetDS;
	freetype::font_data 	our_fontDS;

public:
	TextDS()
	{
		color = Vector3f(1.0, 1.0, 1.0);
		offset = Vector2f(0.0, 0.0);


		colorDS = Vector3f(0.0, 0.0, 0.0);
		offsetDS = Vector2f(3.0, 3.0);
	}

	void setFontDS(const char * path, int size)
	{
    	our_fontDS.init(path, size);
	}
	void setOffsetDS(const Vector2f & _offset)
	{
		offsetDS = _offset;
	}
	void setColorDS(const Vector3f & _color)
	{
		colorDS = _color;
	}



	void Update(float deltaTime){};


	void Render()
	{
		glScalef(1.0, -1.0, 1.0);	

		glColor3f(colorDS.x, colorDS.y, colorDS.z);
		freetype::print(our_fontDS, offsetDS.x+offset.x, offsetDS.y+offset.y, text);

		glColor3f(color.x, color.y, color.z);
		freetype::print(our_font, offset.x, offset.y, text);
	};
};

#endif