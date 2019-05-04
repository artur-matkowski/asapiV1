#include "Uniform.hpp"
#include "LOG.hpp"
#include "Types.hpp"
#include <stdio.h>
#include <string.h>

template<typename T, int size>
Uniform<T, size>::Uniform(const string& str)
{
	uniformName = new char[str.size()];
	strcpy(uniformName, str.c_str());
}

template<typename T, int size>
Uniform<T, size>::~Uniform()
{
	if(uniformName!=0)
		delete uniformName;
}

template<typename T, int size>
void Uniform<T, size>::SetUniform(const T& value, int arreyPosition)
{
	val[arreyPosition] = value;
}

template<typename T, int size>
T& Uniform<T, size>::operator[](int i)
{
	return val[i];
}

template<typename T, int size>
void Uniform<T, size>::glUniform(uint shaderProgramID)
{
	LOG_WARNING("No valid glUniform overload for specified types", 0);
}

template<>
void Uniform<float, 1>::glUniform(uint shaderProgramID)
{
	glUniform1f(glGetUniformLocation(shaderProgramID, uniformName), this->val[0]);
}
template<>
void Uniform<Vector3f, 1>::glUniform(uint shaderProgramID)
{
	glUniform3fv(glGetUniformLocation(shaderProgramID, uniformName), 1, (GLfloat*)this->val);
}
template<>
void Uniform<Vector2f, 1>::glUniform(uint shaderProgramID)
{
	glUniform2fv(glGetUniformLocation(shaderProgramID, uniformName), 1, (GLfloat*)this->val);
}

template class Uniform<float, 1>;
template class Uniform<Vector3f, 1>;
template class Uniform<Vector2f, 1>;
