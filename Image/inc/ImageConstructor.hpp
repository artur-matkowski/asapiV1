#ifndef H_ImageConstructor
#define H_ImageConstructor
#include "Image.hpp"


class ImageConstructor
{
public:
	virtual Image CunstructImageObject()
	{
		
		printf("\nImageConstructor");
		fflush(stdout); 

		return Image(false);
	};
};

#endif
