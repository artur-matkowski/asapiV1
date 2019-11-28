#ifndef H_ImageDataConstructor
#define H_ImageDataConstructor
#include "ImageData.hpp"


class ImageDataConstructor
{
protected:
	void* LoadBinaryDataFromFile(const char* filename, int & size);

public:
	virtual ImageData CunstructImageObject()
	{
		
		printf("\nImageConstructor");
		fflush(stdout); 

		return ImageData(false);
	};
};

#endif
