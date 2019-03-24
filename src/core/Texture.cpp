#include "Texture.hpp"
#include "../../C-Logger/inc/LOG.hpp"

std::map<std::string, uint> Texture::filename2LoadedTextureMap;
std::map<std::string, int> Texture::filename2LoadedTextureCopiesCounter;
uint Texture::m_previouslyBindedTextureID = 999;
Texture::Texture(std::string filename)
{
	Image* texture = 0;

	path = filename;
	std::map<std::string, uint>::iterator it;
	it = filename2LoadedTextureMap.find(filename);


	if(it == filename2LoadedTextureMap.end())
	{
		ImageConstructor* imgConstructor = new pngConstructor(filename);
	    texture = new Image(ImageBuilder::BuildImage(imgConstructor));
		texture->PrepareTexture();
	    delete imgConstructor;
	    filename2LoadedTextureMap[filename] = texture->GetTextureID();
	    filename2LoadedTextureCopiesCounter[path] = 0;
	    LOG_DEBUG("Loading texture for first time %s", filename.c_str());
	}
	else
	{
	    LOG_DEBUG("Founded texture as already loaded %s", filename.c_str());
	}

	m_textureID = texture->GetTextureID();
	m_width = texture->GetWidth();
	m_height = texture->GetHeight();

	filename2LoadedTextureCopiesCounter[path]++;

	delete texture;

}

Texture::~Texture()
{
	filename2LoadedTextureCopiesCounter[path]--;
}