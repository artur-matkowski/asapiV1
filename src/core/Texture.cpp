#include "Texture.hpp"
#include "../../C-Logger/inc/LOG.hpp"

std::map<std::string, Texture*> Texture::filename2LoadedTextureMap;
std::map<std::string, int> Texture::filename2LoadedTextureCopiesCounter;
uint Texture::m_previouslyBindedTextureID = 0;

Texture::Texture(std::string filename)
{
	path = filename;
	std::map<std::string, Texture*>::iterator it;
	it = filename2LoadedTextureMap.find(filename);


	if(it == filename2LoadedTextureMap.end())
	{
		ImageConstructor* imgConstructor = new pngConstructor(filename);
	    Image * texture = new Image(ImageBuilder::BuildImage(imgConstructor));
		texture->PrepareTexture();
	    delete imgConstructor;
	    filename2LoadedTextureMap[filename] = this;
	    filename2LoadedTextureCopiesCounter[path] = 0;
	    LOG_DEBUG("Loading texture for first time %s", filename.c_str());

	    m_textureID = texture->GetTextureID();
	    m_width = texture->GetWidth();
	    m_height = texture->GetHeight();

	    delete texture;
	}
	else
	{
	    m_textureID = filename2LoadedTextureMap[filename]->GetTextureID();
	    m_width = filename2LoadedTextureMap[filename]->GetWidth();
	    m_height = filename2LoadedTextureMap[filename]->GetHeight();

	    LOG_DEBUG("Founded texture as already loaded %s", filename.c_str());
	}

	filename2LoadedTextureCopiesCounter[path]++;

}

Texture::~Texture()
{
	filename2LoadedTextureCopiesCounter[path]--;

	if(filename2LoadedTextureCopiesCounter[path] == 0)
	{
		//TODO delete texture from openGL
	}
}
