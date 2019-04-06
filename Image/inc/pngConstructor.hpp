#ifndef H_pngConstructor
#define H_pngConstructor
#include "ImageConstructor.hpp"
#include <unistd.h>
#include <libgen.h>


class pngConstructor : public ImageConstructor
{
	std::string filename;
public:
	pngConstructor(std::string Filename)
	{
		filename = Filename;
	};

	Image CunstructImageObject();
};

#endif
