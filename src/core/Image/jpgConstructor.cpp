#include "jpgConstructor.hpp"
#include <turbojpeg.h>
#include "Log.hpp"

#define COLOR_COMPONENTS 4

ImageData jpgConstructor::CunstructImageObject()
{
	int _jpegSize; //!< _jpegSize from above
	unsigned char* _compressedImage; //!< _compressedImage from above

	_compressedImage = (unsigned char*) LoadBinaryDataFromFile(filename.c_str(), _jpegSize);

    return CunstructImageObject(_compressedImage, _jpegSize, filename.c_str());
}


ImageData jpgConstructor::CunstructImageObject(unsigned char* _compressedImage, int _jpegSize, const char* sourceName)
{
	int jpegSubsamp, width, height;

	tjhandle _jpegDecompressor = tjInitDecompress();

	tjDecompressHeader2(_jpegDecompressor, _compressedImage, _jpegSize, &width, &height, &jpegSubsamp);

	unsigned char * buffer = new unsigned char[width*height*COLOR_COMPONENTS]; //!< will contain the decompressed image
	
	int result = tjDecompress2(_jpegDecompressor, _compressedImage, _jpegSize, buffer, width, 0/*pitch*/, height, TJPF_RGBA, TJFLAG_ACCURATEDCT);

	if(result != 0)
	{
		if(sourceName != 0)
			Debug::Trace(DebugLevel::WARNING) << "Failed to decompress \""<< sourceName <<"\" " << std::endl;
		else
        	Debug::Trace(DebugLevel::WARNING) << "Failed to decompress jpeg stream frame" << std::endl;

        return ImageData(false);
	}

    Debug::Trace << "jpg loaded w:"<< width <<" h:"<< height <<" fsize:"<< _jpegSize << std::endl;

	tjDestroy(_jpegDecompressor);


    return ImageData(width, height, true, buffer, -1);
}