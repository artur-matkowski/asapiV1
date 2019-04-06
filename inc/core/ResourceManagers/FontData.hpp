#ifndef H_FontData
#define H_FontData
#include "Types.hpp"
#include "OpenGL.hpp"

//Some STL headers
#include <vector>
#include <string>



using std::vector;
using std::string;

class ResourceManagerSystem;


class font_data 
{
	font_data(const char * fname, unsigned int h);
	friend class ResourceManagerSystem;
public:
	float h;			///< Holds the height of the font.
	GLuint * textures;	///< Holds the texture id's 
	GLuint list_base;	///< Holds the first display list id


	~font_data();
};

float print(const font_data &ft_font, float x, float y, const char *fmt, ...) ;


#endif
