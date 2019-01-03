#ifndef H_ImageBuilder
#define H_ImageBuilder
#include "Image.hpp"
#include "pngConstructor.hpp"

class ImageBuilder
{
public:
	static Image BuildImage(ImageConstructor *constructor);
};

#endif
