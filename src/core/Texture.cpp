#include "Texture.hpp"

std::map<std::string, Image*> Texture::filename2LoadedTextureMap;
std::map<std::string, int> Texture::filename2LoadedTextureCopiesCounter;
Texture::Texture(std::string filename)
{
	path = filename;
	std::map<std::string, Image*>::iterator it;
	it = filename2LoadedTextureMap.find(filename);


	if(it == filename2LoadedTextureMap.end())
	{
		ImageConstructor* imgConstructor = new pngConstructor(filename);
	    texture = new Image(ImageBuilder::BuildImage(imgConstructor));
		texture->PrepareTexture();
	    delete imgConstructor;
	    filename2LoadedTextureMap[filename] = texture;
	    filename2LoadedTextureCopiesCounter[path] = 0;
	}
	else
	{
		texture = it->second;
	}

	filename2LoadedTextureCopiesCounter[path]++;

}

Texture::~Texture()
{
	filename2LoadedTextureCopiesCounter[path]--;

	if(texture!=0 && filename2LoadedTextureCopiesCounter[path] <= 0)
		delete texture;
}