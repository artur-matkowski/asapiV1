#include "Uniform.hpp"
#include <stdio.h>
#include <string.h>

/*
template<>
Uniform<float , 1>::Uniform(GLuint _shaderProgramID, const string& _name, const string& shaderName)
	:UniformBase(_shaderProgramID, _name, shaderName)
{
	m_shaderProgram = _shaderProgramID;
	glUseProgram(m_shaderProgram);
	location = glGetUniformLocation(_shaderProgramID, _name.c_str());
	if(location<0)
	{
		Debug::Trace(DebugLevel::ERROR) << "Can not determine uniform location shader:"<< shaderName <<" uniform name:" << _name << std::endl;
	}
	
	val[0] = 1.0f;
	glUniform1f(location, this->val[0]);
	//LOG_DEBUG("Uniform initialization shader:%s programID:%d UniformLocation:%d", _name.c_str(), _shaderProgramID, location);
}

template<>
Uniform<float , 16>::Uniform(GLuint _shaderProgramID, const string& _name, const string& shaderName)
	:UniformBase(_shaderProgramID, _name, shaderName)
{
	m_shaderProgram = _shaderProgramID;
	glUseProgram(m_shaderProgram);
	location = glGetUniformLocation(_shaderProgramID, _name.c_str());
	if(location<0)
	{
		Debug::Trace(DebugLevel::ERROR) << "Can not determine uniform location shader:"<< shaderName <<" uniform name:" << _name << std::endl;
	}
	
	val[0] = 1.0f;
	glUniformMatrix4fv(location, 1, GL_FALSE, this->val);
	//LOG_DEBUG("Uniform initialization shader:%s programID:%d UniformLocation:%d", _name.c_str(), _shaderProgramID, location);
}
*/

/*
template<>
Uniform<Vector3f , 1>::Uniform(GLuint _shaderProgramID, const string& _name, const string& shaderName)
	:UniformBase(_shaderProgramID, _name, shaderName)
{
	m_shaderProgram = _shaderProgramID;
	glUseProgram(m_shaderProgram);
	location = glGetUniformLocation(_shaderProgramID, _name.c_str());
	if(location<0)
	{
		Debug::Trace(DebugLevel::ERROR) << "Can not determine uniform location shader:"<< shaderName <<" uniform name:" << _name << std::endl;
	}

	val[0] = Vector3f(1.0f, 0.0f, 0.0f);
	glUniform3fv(location, 1, (float*)this->val);
	//LOG_DEBUG("Uniform initialization shader:%s programID:%d UniformLocation:%d", _name.c_str(), _shaderProgramID, location);
}
*/
/*
template<>
Uniform<Vector4f , 1>::Uniform(GLuint _shaderProgramID, const string& _name, const string& shaderName)
	:UniformBase(_shaderProgramID, _name, shaderName)
{
	m_shaderProgram = _shaderProgramID;
	glUseProgram(m_shaderProgram);
	location = glGetUniformLocation(_shaderProgramID, _name.c_str());
	if(location<0)
	{
		Debug::Trace(DebugLevel::ERROR) << "Can not determine uniform location shader:"<< shaderName <<" uniform name:" << _name << std::endl;
	}

	val[0] = Vector4f(1.0f, 0.0f, 0.0f, 1.0f);
	glUniform4fv(location, 1, (float*)this->val);
	//LOG_DEBUG("Uniform initialization shader:%s programID:%d UniformLocation:%d", _name.c_str(), _shaderProgramID, location);
}
*/

/*
template<>
Uniform<Vector2f , 1>::Uniform(GLuint _shaderProgramID, const string& _name, const string& shaderName)
	:UniformBase(_shaderProgramID, _name, shaderName)
{
	m_shaderProgram = _shaderProgramID;
	glUseProgram(m_shaderProgram);
	location = glGetUniformLocation(_shaderProgramID, _name.c_str());
	if(location<0)
	{
		Debug::Trace(DebugLevel::ERROR) << "Can not determine uniform location shader:"<< shaderName <<" uniform name:" << _name << std::endl;
	}

	val[0] = Vector2f(0.0f, 0.0f);
	glUniform2fv(location, 1, (float*)this->val);
	//LOG_DEBUG("Uniform initialization shader:%s programID:%d UniformLocation:%d", _name.c_str(), _shaderProgramID, location);
}
*/