#ifndef H_jpgConstructor
#define H_jpgConstructor
#include "ImageConstructor.hpp"
#include <unistd.h>
#include <libgen.h>


class jpgConstructor : public ImageConstructor
{
	std::string filename;
public:
	jpgConstructor(std::string Filename)
	{
		filename = Filename;
	};

	Image CunstructImageObject();
};

#endif