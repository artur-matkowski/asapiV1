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
/*
template<typename T, int size>
SharedPtr<Uniform<T, size>> ResourceManagerSystem::ObtainUniformData(GLuint shaderID, const string& uniformname)
{
	map<pair<GLuint, string>, SharedPtr<UniformBase>>::iterator it;
	it = shaderID_uniformname2ShaderUniformMap.find(pair<GLuint, string>(shaderID, uniformname));


	if(it == shaderID_uniformname2ShaderUniformMap.end())
	{
		shaderID_uniformname2ShaderUniformMap.insert( pair<pair<GLuint, string>, SharedPtr<UniformBase>>(pair<GLuint, string>(shaderID, uniformname), new Uniform<T, size>(shaderID, uniformname)));
	}

	return shaderID_uniformname2ShaderUniformMap[pair<GLuint, string>(shaderID, uniformname)];
}
*/