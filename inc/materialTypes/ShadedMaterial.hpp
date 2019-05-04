#ifndef H_ShadedMaterial
#define H_ShadedMaterial
#include <map>
#include <string>
#include <vector>
#include "MaterialBase.hpp"
#include "SharedPtr.hpp"
#include "Shader.hpp"
#include "Uniform.hpp"

using std::map;
using std::string;
using std::vector;

class ShadedMaterial: public MaterialBase
{
	SharedPtr<Shader> m_shaderProgram;
	
	int uniormCount = 0;
	UniformBase** uniforms = 0;
	map<string, UniformBase*> uniformMap;


	int texturesCount = 0;
	UniformTexture** textures = 0;
	map<string, UniformTexture*> textureMap;

	float height = 0.0f;
	float width = 0.0f;

public:
	ShadedMaterial(const string& shadername, const Vector2f& dims, const vector<UniformBase*>&);
	~ShadedMaterial();
	
	UniformBase* GetUniform(const string&);
	UniformTexture* GetTextureUniform(const string&);

	void Render();

	void SetTextures(const vector<string>& imageNames, const vector<string>& uniformNames);
};

#endif
