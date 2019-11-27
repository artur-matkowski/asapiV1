#ifndef H_ImageBuilder
#define H_ImageBuilder
#include "Image.hpp"
#include "pngConstructor.hpp"
#include "jpgConstructor.hpp"

class ImageBuilder
{
public:
	static Image BuildImage(ImageConstructor *constructor);
	static Image BuildImage(const char* filepath);
};

#endif
