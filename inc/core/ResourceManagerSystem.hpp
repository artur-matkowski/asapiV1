#ifndef H_ResourceManagerSystem
#define H_ResourceManagerSystem
#include <map>
#include <string>
class ResourceManagerSystem;
#include "SharedPtr.hpp"
#include "Texture.hpp"
#include "Shader.hpp"
#include "FontData.hpp"

using std::pair;
using std::map;
using std::string;

class ResourceManagerSystem
{
	map<string, SharedPtr<Texture>> 				filename2LoadedTextureMap;
	map<string, SharedPtr<Shader>> 					filename2LoadedShaderMap;
	map<pair<string, int>, SharedPtr<font_data>> 	filename_size2LoadedFontDataMap;
public:

	SharedPtr<Texture> 				ObtainTexture(const string& filename);
	SharedPtr<Shader> 				ObtainShader(const string& filename);
	SharedPtr<font_data>  			ObtainFontData(const string& filename, int fontSize);
};

#endif
