#include "Shader.hpp"
#include "OpenGL.hpp"
#include <vector>
#include <fstream>
#include <sstream>
#include "OgleSystems.hpp"
#include "Log.hpp"



uint Shader::lastUsedProgram = 0;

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

		Debug::Trace(DebugLevel::ERROR) << "Impossible to open "<< vertex_file_path <<". Are you in the right directory ? Don't forget to read the FAQ !" << std::endl;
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
	Debug::Trace(DebugLevel::INFO) << "Compiling shader : " << vertex_file_path << std::endl;
	char const * VertexSourcePointer = VertexShaderCode.c_str();
	glShaderSource(VertexShaderID, 1, &VertexSourcePointer , NULL);
	glCompileShader(VertexShaderID);

	// Check Vertex Shader
	glGetShaderiv(VertexShaderID, GL_COMPILE_STATUS, &Result);
	glGetShaderiv(VertexShaderID, GL_INFO_LOG_LENGTH, &InfoLogLength);
	if ( InfoLogLength > 0 ){
		std::vector<char> VertexShaderErrorMessage(InfoLogLength+1);
		glGetShaderInfoLog(VertexShaderID, InfoLogLength, NULL, &VertexShaderErrorMessage[0]);
		Debug::Trace(DebugLevel::ERROR) << &VertexShaderErrorMessage[0] << std::endl;
	}

	// Compile Fragment Shader
	Debug::Trace(DebugLevel::INFO) << "Compiling shader : " << fragment_file_path << std::endl;
	char const * FragmentSourcePointer = FragmentShaderCode.c_str();
	glShaderSource(FragmentShaderID, 1, &FragmentSourcePointer , NULL);
	glCompileShader(FragmentShaderID);

	// Check Fragment Shader
	glGetShaderiv(FragmentShaderID, GL_COMPILE_STATUS, &Result);
	glGetShaderiv(FragmentShaderID, GL_INFO_LOG_LENGTH, &InfoLogLength);
	if ( InfoLogLength > 0 ){
		std::vector<char> FragmentShaderErrorMessage(InfoLogLength+1);
		glGetShaderInfoLog(FragmentShaderID, InfoLogLength, NULL, &FragmentShaderErrorMessage[0]);
		Debug::Trace(DebugLevel::ERROR) << FragmentShaderErrorMessage[0] << std::endl;
	}

	// Link the program
	Debug::Trace(DebugLevel::INFO) << "Linking program" << std::endl;
	GLuint ProgramID = glCreateProgram();
	glAttachShader(ProgramID, VertexShaderID);
	glAttachShader(ProgramID, FragmentShaderID);


	glBindAttribLocation(ProgramID, POSITION_UNIFORM_LOCATION, POSITION_UNIFORM_NAME);
	glBindAttribLocation(ProgramID, TEXCOORD0_UNIFORM_LOCATION, TEXCOORD0_UNIFORM_NAME);
	glBindAttribLocation(ProgramID, MODELVIEWMATRIX_UNIFORM_LOCATION, MODELVIEWMATRIX_UNIFORM_NAME);
	//glBindAttribLocation(ProgramID, PROJECTIONMATRIX_UNIFORM_LOCATION, PROJECTIONMATRIX_UNIFORM_NAME);

	glLinkProgram(ProgramID);

	// Check the program
	glGetProgramiv(ProgramID, GL_LINK_STATUS, &Result);
	glGetProgramiv(ProgramID, GL_INFO_LOG_LENGTH, &InfoLogLength);
	if ( InfoLogLength > 0 ){
		std::vector<char> ProgramErrorMessage(InfoLogLength+1);
		glGetProgramInfoLog(ProgramID, InfoLogLength, NULL, &ProgramErrorMessage[0]);
		Debug::Trace(DebugLevel::ERROR) << ProgramErrorMessage[0] << std::endl;
	}
	
	glDetachShader(ProgramID, VertexShaderID);
	glDetachShader(ProgramID, FragmentShaderID);
	
	glDeleteShader(VertexShaderID);
	glDeleteShader(FragmentShaderID);

	return ProgramID;
}



Shader::Shader(const string& shaderName)
{
	m_programName = shaderName;


	string fragAddr = m_programName + string(FRAG_EXTENSION);
	string vertAddr = m_programName + string(VERT_EXTENSION);

	m_ShaderID = LoadShaders(vertAddr.c_str(), fragAddr.c_str());
}
Shader::~Shader()
{

}

void Shader::UseShaderProgram()
{
	if(lastUsedProgram != m_ShaderID)
	{
		glUseProgram(m_ShaderID);
		lastUsedProgram = m_ShaderID;
	}
}


void Shader::ResetShaderProgram()
{
	if(lastUsedProgram != 0)
	{
		glUseProgram(0);
		lastUsedProgram = 0;
	}
}

