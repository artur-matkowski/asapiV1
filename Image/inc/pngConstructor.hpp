#ifndef H_pngConstructor
#define H_pngConstructor
#include "ImageDataConstructor.hpp"
#include <unistd.h>
#include <libgen.h>


class pngConstructor : public ImageDataConstructor
{
	std::string filename;
public:
	pngConstructor(std::string Filename)
	{
		filename = Filename;
	};

	ImageData CunstructImageObject();
};

#endif
