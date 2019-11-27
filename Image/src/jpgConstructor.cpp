#include "jpgConstructor.hpp"
#include <turbojpeg.h>
#include "LOG.hpp"

#define COLOR_COMPONENTS 4

Image jpgConstructor::CunstructImageObject()
{
	int _jpegSize; //!< _jpegSize from above
	unsigned char* _compressedImage; //!< _compressedImage from above

	_compressedImage = (unsigned char*) LoadBinaryDataFromFile(filename.c_str(), _jpegSize);

	int jpegSubsamp, width, height;

	tjhandle _jpegDecompressor = tjInitDecompress();

	tjDecompressHeader2(_jpegDecompressor, _compressedImage, _jpegSize, &width, &height, &jpegSubsamp);

	unsigned char buffer[width*height*COLOR_COMPONENTS]; //!< will contain the decompressed image
	tjDecompress2(_jpegDecompressor, _compressedImage, _jpegSize, buffer, width, 0/*pitch*/, height, TJPF_RGB, TJFLAG_FASTDCT);


    LOG_DEBUG("jpg loaded w:%d h:%d fsize:%d", width, height, _jpegSize);

	tjDestroy(_jpegDecompressor);

	//Dispouse(_compressedImage);



    return Image(width, height, true, _compressedImage, -1);
}