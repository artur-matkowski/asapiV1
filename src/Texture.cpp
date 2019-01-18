#include "Texture.hpp"

std::map<std::string, Image*> Texture::filename2LoadedTextureMap;

Texture::Texture(std::string filename)
{
	std::map<std::string, Image*>::iterator it;
	it = filename2LoadedTextureMap.find(filename);


	if(it == filename2LoadedTextureMap.end())
	{
		ImageConstructor* imgConstructor = new pngConstructor(filename);
	    texture = new Image(ImageBuilder::BuildImage(imgConstructor));
	    delete imgConstructor;
	}
	else
	{
		outSourcedTexture = it->second;
	}

}

Texture::~Texture()
{
	if(texture!=0)
		delete texture;
}