#ifndef H_ResourceManagerSystem
#define H_ResourceManagerSystem
#include <map>
#include <string>
class ResourceManagerSystem;
#include "SharedPtr.hpp"
#include "Texture.hpp"
#include "Shader.hpp"
#include "FontData.hpp"
#include "Uniform.hpp"

using std::pair;
using std::map;
using std::string;

class ResourceManagerSystem
{
	map<string, SharedPtr<Texture>> 				filename2LoadedTextureMap;
	map<string, SharedPtr<Shader>> 					filename2LoadedShaderMap;
	map<pair<string, int>, SharedPtr<font_data>> 	filename_size2LoadedFontDataMap;
	map<pair<GLuint, string>, SharedPtr<UniformBase>> 	shaderID_uniformname2ShaderUniformMap;
public:

	SharedPtr<Texture> 				ObtainTexture(const string& filename);
	SharedPtr<Shader> 				ObtainShader(const string& filename);
	SharedPtr<font_data>  			ObtainFontData(const string& filename, int fontSize);
	
	template<typename T, int size>
	SharedPtr<Uniform<T, size>>  		ObtainUniformData(GLuint shaderID, const string& uniformname)
	{
		map<pair<GLuint, string>, SharedPtr<UniformBase>>::iterator it;
		it = shaderID_uniformname2ShaderUniformMap.find(pair<GLuint, string>(shaderID, uniformname));


		if(it == shaderID_uniformname2ShaderUniformMap.end())
		{
			shaderID_uniformname2ShaderUniformMap.insert( pair<pair<GLuint, string>, SharedPtr<UniformBase>>(pair<GLuint, string>(shaderID, uniformname), new Uniform<T, size>(shaderID, uniformname)));
		}

		return shaderID_uniformname2ShaderUniformMap[pair<GLuint, string>(shaderID, uniformname)];
	}

};

#endif
