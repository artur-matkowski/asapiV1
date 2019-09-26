#include "Uniform.hpp"
#include <stdio.h>
#include <string.h>


template<>
Uniform<float , 1>::Uniform(GLuint _shaderProgramID, const string& _name)
	:UniformBase(_shaderProgramID, _name)
{
	m_shaderProgram = _shaderProgramID;
	glUseProgram(m_shaderProgram);
	location = glGetUniformLocation(_shaderProgramID, _name.c_str());

	val[0] = 1.0f;
	glUniform1f(location, this->val[0]);
	//LOG_DEBUG("Uniform initialization shader:%s programID:%d UniformLocation:%d", _name.c_str(), _shaderProgramID, location);
}


template<>
Uniform<Vector3f , 1>::Uniform(GLuint _shaderProgramID, const string& _name)
	:UniformBase(_shaderProgramID, _name)
{
	m_shaderProgram = _shaderProgramID;
	glUseProgram(m_shaderProgram);
	location = glGetUniformLocation(_shaderProgramID, _name.c_str());

	val[0] = Vector3f(1.0f, 0.0f, 0.0f);
	glUniform3fv(location, 1, (float*)this->val);
	//LOG_DEBUG("Uniform initialization shader:%s programID:%d UniformLocation:%d", _name.c_str(), _shaderProgramID, location);
}

template<>
Uniform<Vector2f , 1>::Uniform(GLuint _shaderProgramID, const string& _name)
	:UniformBase(_shaderProgramID, _name)
{
	m_shaderProgram = _shaderProgramID;
	glUseProgram(m_shaderProgram);
	location = glGetUniformLocation(_shaderProgramID, _name.c_str());

	val[0] = Vector2f(0.0f, 0.0f);
	glUniform2fv(location, 1, (float*)this->val);
	//LOG_DEBUG("Uniform initialization shader:%s programID:%d UniformLocation:%d", _name.c_str(), _shaderProgramID, location);
}