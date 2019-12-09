#ifndef H_ResourceManagerSystem
#define H_ResourceManagerSystem
#include <map>
#include <string>
class ResourceManagerSystem;
#include "SharedPtr.hpp"
#include "Texture.hpp"
#include "TextureStream.hpp"
#include "Shader.hpp"
#include "FontData.hpp"
#include "FontStyle.hpp"
#include "Uniform.hpp"

using std::pair;
using std::map;
using std::string;

class ResourceManagerSystem
{
	map<string, SharedPtr<Texture>> 					filename2LoadedTextureMap;
	map<int, SharedPtr<TextureStream>> 					filename2LoadedTextureStreamMap;
	map<string, SharedPtr<Shader>> 						filename2LoadedShaderMap;
	map<pair<string, int>, SharedPtr<font_data>> 		filename_size2LoadedFontDataMap;
	map<pair<string, int>, SharedPtr<FontStyle>> 		filename_size2LoadedFontStyleMap;
	map<pair<GLuint, string>, SharedPtr<UniformBase>> 	shaderID_uniformname2ShaderUniformMap;
public:

	SharedPtr<Texture> 				ObtainTexture(const string& filename);
	SharedPtr<TextureStream> 		ObtainTexture(const int port);
	SharedPtr<Shader> 				ObtainShader(const string& filename);
	SharedPtr<font_data>  			ObtainFontData(const string& filename, int fontSize);
	SharedPtr<FontStyle>  			ObtainFontStyle(const string& filename, int fontSize);
	
	template<typename T, int size>
	SharedPtr<Uniform<T, size>>  		ObtainUniformData(GLuint shaderID, const string& uniformname, const string& shadermname)
	{
		pair<GLuint, string> keyPair(shaderID, uniformname.c_str());

		//LOG_DEBUG("Obtaining Uniform name:%s programID:%d   key:%d-%s", uniformname.c_str(), shaderID, keyPair.first, keyPair.second.c_str());
		map<pair<GLuint, string>, SharedPtr<UniformBase>>::iterator it;
		it = shaderID_uniformname2ShaderUniformMap.find(keyPair);


		if(it == shaderID_uniformname2ShaderUniformMap.end())
		{
			shaderID_uniformname2ShaderUniformMap.insert( pair<pair<GLuint, string>, SharedPtr<UniformBase>>(keyPair, new Uniform<T, size>(shaderID, uniformname, shadermname)));
		}

		//LOG_DEBUG("Returning obtained uniform addres:%d", (long int)&(*shaderID_uniformname2ShaderUniformMap[keyPair]));

		return shaderID_uniformname2ShaderUniformMap[keyPair];
	}

};

#endif
