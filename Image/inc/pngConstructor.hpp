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
		char result[256] = {0}, *path;
		ssize_t count = readlink("/proc/self/exe", result, 256);
		if (count != -1)
		{
			path = dirname(result);
		}
		filename = std::string(path) + "/" + Filename;
	};

	Image CunstructImageObject();
};

#endif
