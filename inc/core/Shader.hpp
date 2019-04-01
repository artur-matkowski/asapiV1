#ifndef H_Shader
#define H_Shader
#include <map>
#include <string>

using std::map;
using std::string;

#define FRAG_EXTENSION ".frag.glsl"
#define VERT_EXTENSION ".vert.glsl"

class Shader
{
	static map<string, uint>  shaderProgramIDs;
	static uint lastUsedProgram;

	uint m_ShaderID;
	string m_programName;

public:
	void LoadShaderProgram(const string& shaderName);
	void UseShaderProgram();
	void ResetShaderProgram();

	uint GetProgramID()
	{
		return m_ShaderID;
	}



};

#endif