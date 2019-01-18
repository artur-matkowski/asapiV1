#ifndef H_Texture
#define H_Texture
#include "../Image/inc/ImageBuilder.hpp"
#include "ComponentBase.hpp"
#include <map>

class Texture: public ComponentBase
{
	Image* texture = 0;
	Image* outSourcedTexture = 0;
	static std::map<std::string, Image*> filename2LoadedTextureMap;


public:
	Texture(std::string filename);
	~Texture();

	Image& GetTexture()
	{

		return texture!=0 ? *texture : *outSourcedTexture;
	}

	ComponentType ComponentTypeID()
	{
		return TEXTURE;
	}
};

#endif
