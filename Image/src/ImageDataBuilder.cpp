#include "ImageDataBuilder.hpp"


 ImageData ImageDataBuilder::BuildImageData(ImageDataConstructor *constructor)
{
	return constructor->CunstructImageObject();
}