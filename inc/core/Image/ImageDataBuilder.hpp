#ifndef H_ImageDataBuilder
#define H_ImageDataBuilder
#include "ImageData.hpp"
#include "pngConstructor.hpp"
#include "jpgConstructor.hpp"

class ImageDataBuilder
{
public:
	static ImageData BuildImageData(ImageDataConstructor *constructor);
	static ImageData BuildImageData(const char* filepath);
};

#endif
