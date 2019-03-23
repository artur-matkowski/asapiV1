#include "Texture.hpp"
#include "../../C-Logger/inc/LOG.hpp"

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
	    LOG_DEBUG("Loading texture for first time %s", filename.c_str());
	}
	else
	{
		texture = it->second;
	    LOG_DEBUG("Founded texture as already loaded %s", filename.c_str());
	}

	filename2LoadedTextureCopiesCounter[path]++;

}

Texture::~Texture()
{
	filename2LoadedTextureCopiesCounter[path]--;

	if(texture!=0 && filename2LoadedTextureCopiesCounter[path] <= 0)
		delete texture;
}