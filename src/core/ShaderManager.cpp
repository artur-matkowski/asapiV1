#include "ShaderManager.hpp"
#include "OpenGL.hpp"
#include <vector>
#include <fstream>
#include <sstream>
#include "OgleSystems.hpp"
#include "../../C-Logger/inc/LOG.hpp"


map<string, uint>  ShaderManager::shaderProgramIDs;
uint ShaderManager::lastUsedProgram = 0;

GLuint LoadShaders(const char * vertex_file_path,const char * fragment_file_path){

	// Create the shaders
	GLuint VertexShaderID = glCreateShader(GL_VERTEX_SHADER);
	GLuint FragmentShaderID = glCreateShader(GL_FRAGMENT_SHADER);

	// Read the Vertex Shader code from the file
	std::string VertexShaderCode;
	std::ifstream VertexShaderStream(vertex_file_path, std::ios::in);
	if(VertexShaderStream.is_open()){
		std::stringstream sstr;
		sstr << VertexShaderStream.rdbuf();
		VertexShaderCode = sstr.str();
		VertexShaderStream.close();
	}else{
		LOG_ERROR("Impossible to open %s. Are you in the right directory ? Don't forget to read the FAQ !", vertex_file_path);
		return -1;
	}

	// Read the Fragment Shader code from the file
	std::string FragmentShaderCode;
	std::ifstream FragmentShaderStream(fragment_file_path, std::ios::in);
	if(FragmentShaderStream.is_open()){
		std::stringstream sstr;
		sstr << FragmentShaderStream.rdbuf();
		FragmentShaderCode = sstr.str();
		FragmentShaderStream.close();
	}

	GLint Result = GL_FALSE;
	int InfoLogLength;

	// Compile Vertex Shader
	LOG_INFO("Compiling shader : %s", vertex_file_path);
	char const * VertexSourcePointer = VertexShaderCode.c_str();
	glShaderSource(VertexShaderID, 1, &VertexSourcePointer , NULL);
	glCompileShader(VertexShaderID);

	// Check Vertex Shader
	glGetShaderiv(VertexShaderID, GL_COMPILE_STATUS, &Result);
	glGetShaderiv(VertexShaderID, GL_INFO_LOG_LENGTH, &InfoLogLength);
	if ( InfoLogLength > 0 ){
		std::vector<char> VertexShaderErrorMessage(InfoLogLength+1);
		glGetShaderInfoLog(VertexShaderID, InfoLogLength, NULL, &VertexShaderErrorMessage[0]);
		LOG_ERROR("%s", &VertexShaderErrorMessage[0]);
	}

	// Compile Fragment Shader
	LOG_INFO("Compiling shader : %s", fragment_file_path);
	char const * FragmentSourcePointer = FragmentShaderCode.c_str();
	glShaderSource(FragmentShaderID, 1, &FragmentSourcePointer , NULL);
	glCompileShader(FragmentShaderID);

	// Check Fragment Shader
	glGetShaderiv(FragmentShaderID, GL_COMPILE_STATUS, &Result);
	glGetShaderiv(FragmentShaderID, GL_INFO_LOG_LENGTH, &InfoLogLength);
	if ( InfoLogLength > 0 ){
		std::vector<char> FragmentShaderErrorMessage(InfoLogLength+1);
		glGetShaderInfoLog(FragmentShaderID, InfoLogLength, NULL, &FragmentShaderErrorMessage[0]);
		LOG_ERROR("%s", &FragmentShaderErrorMessage[0]);
	}

	// Link the program
	LOG_INFO("Linking program", 0);
	GLuint ProgramID = glCreateProgram();
	glAttachShader(ProgramID, VertexShaderID);
	glAttachShader(ProgramID, FragmentShaderID);
	glLinkProgram(ProgramID);

	// Check the program
	glGetProgramiv(ProgramID, GL_LINK_STATUS, &Result);
	glGetProgramiv(ProgramID, GL_INFO_LOG_LENGTH, &InfoLogLength);
	if ( InfoLogLength > 0 ){
		std::vector<char> ProgramErrorMessage(InfoLogLength+1);
		glGetProgramInfoLog(ProgramID, InfoLogLength, NULL, &ProgramErrorMessage[0]);
		LOG_ERROR("%s", &ProgramErrorMessage[0]);
	}
	
	glDetachShader(ProgramID, VertexShaderID);
	glDetachShader(ProgramID, FragmentShaderID);
	
	glDeleteShader(VertexShaderID);
	glDeleteShader(FragmentShaderID);

	return ProgramID;
}



void ShaderManager::LoadShaderProgram(const string& shaderName)
{
	m_programName = shaderName;
	std::map<string, uint>::iterator it;
	it = shaderProgramIDs.find(m_programName);


	if(it == shaderProgramIDs.end())
	{
		string fragAddr = OGLESYSTEMS::getPathToExeFolder() + m_programName + string(FRAG_EXTENSION);
		string vertAddr = OGLESYSTEMS::getPathToExeFolder() + m_programName + string(VERT_EXTENSION);

		m_ShaderID = LoadShaders(vertAddr.c_str(), fragAddr.c_str());

		shaderProgramIDs[m_programName] = m_ShaderID;
	}
	else
	{
		m_ShaderID = shaderProgramIDs[m_programName];
	}

}

void ShaderManager::UseShaderProgram()
{
	if(lastUsedProgram != m_ShaderID)
	{
		glUseProgram(m_ShaderID);
		lastUsedProgram = m_ShaderID;
	}
}


void ShaderManager::ResetShaderProgram()
{
	if(lastUsedProgram != 0)
	{
		glUseProgram(0);
		lastUsedProgram = 0;
	}
}

