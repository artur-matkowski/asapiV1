#include "ImageDataConstructor.hpp"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "Log.hpp"


void* ImageDataConstructor::LoadBinaryDataFromFile(const char* filename,  int & size)
{
	FILE *fp;
 
    if ((fp = fopen(filename, "rb")) == NULL)
    {
        Debug::Trace(DebugLevel::WARNING) << "File \""<< filename <<"\" not founded" << std::endl;
        return 0;
    }

    fseek(fp, 0, SEEK_END); // seek to end of file
	size = ftell(fp); // get current file pointer
	fseek(fp, 0, SEEK_SET); // seek back to beginning of file
	// proceed with allocating memory and reading the file

	void* mem = (void*) malloc(size);

	if( fread(mem, size, 1, fp) != 1)
	{
		Debug::Trace(DebugLevel::WARNING) << "Error while loading file " << filename;
		return 0;
	}

	return mem;
}
