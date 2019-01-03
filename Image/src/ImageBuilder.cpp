#include "ImageBuilder.hpp"


Image ImageBuilder::BuildImage(ImageConstructor *constructor)
{
	return constructor->CunstructImageObject();
}