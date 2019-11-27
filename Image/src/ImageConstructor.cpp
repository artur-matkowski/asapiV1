#include "ImageConstructor.hpp"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "LOG.hpp"


void* ImageConstructor::LoadBinaryDataFromFile(const char* filename,  int & size)
{
	FILE *fp;
 
    if ((fp = fopen(filename, "rb")) == NULL)
    {
        LOG_WARNING("File \"%s\" not founded", filename);
        return 0;
    }

    fseek(fp, 0, SEEK_END); // seek to end of file
	size = ftell(fp); // get current file pointer
	fseek(fp, 0, SEEK_SET); // seek back to beginning of file
	// proceed with allocating memory and reading the file

	void* mem = (void*) malloc(size);

	if( fread(mem, size, 1, fp) != 1)
	{
		LOG_WARNING("Error while loading file %s", filename);
		return 0;
	}

	return mem;
}


void ImageConstructor::Dispouse(void* mem)
{
	free(mem);
}