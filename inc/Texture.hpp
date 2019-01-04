#ifndef H_Texture
#define H_Texture
#include "../Image/inc/ImageBuilder.hpp"
#include "ComponentBase.hpp"

class Texture: public ComponentBase
{
	Image* texture = 0;
public:
	Texture(std::string filename);
	~Texture();

	Image& GetTexture()
	{
		return *texture;
	}

	ComponentType ComponentTypeID()
	{
		return TEXTURE;
	}
};

#endif
