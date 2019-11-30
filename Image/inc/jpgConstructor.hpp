#ifndef H_jpgConstructor
#define H_jpgConstructor
#include "ImageDataConstructor.hpp"
#include <unistd.h>
#include <libgen.h>


class jpgConstructor : public ImageDataConstructor
{
	std::string filename;
public:
	jpgConstructor(std::string Filename)
	{
		filename = Filename;
	};


	ImageData CunstructImageObject();
	ImageData CunstructImageObject(unsigned char* _compressedImage, int _jpegSize, const char* sourceName = 0);
};

#endif