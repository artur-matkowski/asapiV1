#include <turbojpeg.h>

int main()
{
	const int COLOR_COMPONENTS = 3;
	{
		const int JPEG_QUALITY = 75;
		int _width = 1920;
		int _height = 1080;
		long unsigned int _jpegSize = 0;
		unsigned char* _compressedImage = 0; //!< Memory is allocated by tjCompress2 if _jpegSize == 0
		unsigned char buffer[_width*_height*COLOR_COMPONENTS]; //!< Contains the uncompressed image

		tjhandle _jpegCompressor = tjInitCompress();

		tjCompress2(_jpegCompressor, buffer, _width, 0, _height, TJPF_RGB,
		          &_compressedImage, &_jpegSize, TJSAMP_444, JPEG_QUALITY,
		          TJFLAG_FASTDCT);

		tjDestroy(_jpegCompressor);

		//to free the memory allocated by TurboJPEG (either by tjAlloc(), 
		//or by the Compress/Decompress) after you are done working on it:
		tjFree(_compressedImage);
	}

	{
		long unsigned int _jpegSize; //!< _jpegSize from above
		unsigned char* _compressedImage; //!< _compressedImage from above

		int jpegSubsamp, width, height;
		unsigned char buffer[width*height*COLOR_COMPONENTS]; //!< will contain the decompressed image

		tjhandle _jpegDecompressor = tjInitDecompress();

		tjDecompressHeader2(_jpegDecompressor, _compressedImage, _jpegSize, &width, &height, &jpegSubsamp);

		tjDecompress2(_jpegDecompressor, _compressedImage, _jpegSize, buffer, width, 0/*pitch*/, height, TJPF_RGB, TJFLAG_FASTDCT);

		tjDestroy(_jpegDecompressor);
	}
}