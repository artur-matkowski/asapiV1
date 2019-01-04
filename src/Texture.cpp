#include "Texture.hpp"


Texture::Texture(std::string filename)
{
	ImageConstructor* imgConstructor = new pngConstructor(filename);
    texture = new Image(ImageBuilder::BuildImage(imgConstructor));
    delete imgConstructor;
}

Texture::~Texture()
{
	if(texture!=0)
		delete texture;
}