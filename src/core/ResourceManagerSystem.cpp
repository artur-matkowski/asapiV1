#include "ResourceManagerSystem.hpp"
#include "OgleSystems.hpp"


#define BASSETOLDERPATH OGLESYSTEMS::getPathToAssetFolder()

#define IMAGERPATH(s) (BASSETOLDERPATH + "/assets/Images/" + s)
#define SHADERRPATH(s) (BASSETOLDERPATH + "/assets/Shaders/" + s)
#define FONTRPATH(s) (BASSETOLDERPATH + "/assets/Fonts/" + s)

SharedPtr<Texture> ResourceManagerSystem::ObtainTexture(const string& filename)
{
	map<string, SharedPtr<Texture>>::iterator it;
	it = filename2LoadedTextureMap.find(filename);


	if(it == filename2LoadedTextureMap.end())
	{
		filename2LoadedTextureMap.insert( std::pair<string, SharedPtr<Texture>>(filename, new Texture( IMAGERPATH(filename) )));
	}

	return filename2LoadedTextureMap[filename];
}

SharedPtr<TextureStream> ResourceManagerSystem::ObtainTexture(const int port)
{
	map<int, SharedPtr<TextureStream>>::iterator it;
	it = filename2LoadedTextureStreamMap.find(port);


	if(it == filename2LoadedTextureStreamMap.end())
	{
		filename2LoadedTextureStreamMap.insert( std::pair<int, SharedPtr<TextureStream>>(port, new TextureStream( port )));
	}

	return filename2LoadedTextureStreamMap[port];
}
SharedPtr<Shader> ResourceManagerSystem::ObtainShader(const string& filename)
{
	map<string, SharedPtr<Shader>>::iterator it;
	it = filename2LoadedShaderMap.find(filename);


	if(it == filename2LoadedShaderMap.end())
	{
		filename2LoadedShaderMap.insert( std::pair<string, SharedPtr<Shader>>(filename, new Shader(SHADERRPATH(filename))));
	}

	return filename2LoadedShaderMap[filename];
}
SharedPtr<font_data> ResourceManagerSystem::ObtainFontData(const string& filename, int size)
{
	map<pair<string, int>, SharedPtr<font_data>>::iterator it;
	it = filename_size2LoadedFontDataMap.find(pair<string, int>(filename, size));


	if(it == filename_size2LoadedFontDataMap.end())
	{
		filename_size2LoadedFontDataMap.insert( pair<pair<string, int>, SharedPtr<font_data>>(pair<string, int>(filename, size), new font_data(FONTRPATH(filename).c_str(), size)));
	}

	return filename_size2LoadedFontDataMap[pair<string, int>(filename, size)];
}

SharedPtr<FontStyle> ResourceManagerSystem::ObtainFontStyle(const string& filename, int size)
{
	map<pair<string, int>, SharedPtr<FontStyle>>::iterator it;
	it = filename_size2LoadedFontStyleMap.find(pair<string, int>(filename, size));


	if(it == filename_size2LoadedFontStyleMap.end())
	{
		filename_size2LoadedFontStyleMap.insert( pair<pair<string, int>, SharedPtr<FontStyle>>(pair<string, int>(filename, size), new FontStyle(FONTRPATH(filename).c_str(), size)));
	}

	return filename_size2LoadedFontStyleMap[pair<string, int>(filename, size)];
}
