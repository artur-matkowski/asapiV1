#ifndef H_ImageConstructor
#define H_ImageConstructor
#include "Image.hpp"


class ImageConstructor
{
protected:
	void* LoadBinaryDataFromFile(const char* filename, int & size);
	void Dispouse(void*);
public:
	virtual Image CunstructImageObject()
	{
		
		printf("\nImageConstructor");
		fflush(stdout); 

		return Image(false);
	};
};

#endif
