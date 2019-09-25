#include "Uniform.hpp"
#include "LOG.hpp"
#include "Types.hpp"
#include <stdio.h>
#include <string.h>

template<typename T, int size>
Uniform<T, size>::Uniform(GLuint _shaderProgramID, const string& _name)
	:UniformBase(_shaderProgramID, _name)
{
	m_shaderProgram = _shaderProgramID;
	glUseProgram(m_shaderProgram);
	location = glGetUniformLocation(_shaderProgramID, _name.c_str());
	LOG_DEBUG("Uniform initialization shader:%s programID:%d UniformLocation:%d", _name.c_str(), _shaderProgramID, location);
}

template<typename T, int size>
Uniform<T, size>::~Uniform()
{
}

template<typename T, int size>
void Uniform<T, size>::SetUniform(const T& value, int arreyPosition)
{
	LOG_WARNING("No valid glUniform overload for specified types", 0);
}

template<>
void Uniform<float, 1>::SetUniform(const float& value, int arreyPosition)
{
	//if(val[0] != value)
	{
		glUseProgram(m_shaderProgram);
		val[0] = value;
		glUniform1f(location, this->val[0]);
	}
}
template<>
void Uniform<Vector3f, 1>::SetUniform(const Vector3f& value, int arreyPosition)
{
	//if(val[0] != value)
	{
		glUseProgram(m_shaderProgram);
		val[0] = value;
		glUniform3fv(location, 1, (float*)this->val);
	}
}
template<>
void Uniform<Vector2f, 1>::SetUniform(const Vector2f& value, int arreyPosition)
{
	//if(val[0] != value)
	{
		glUseProgram(m_shaderProgram);
		val[0] = value;
		glUniform2fv(location, 1, (float*)this->val);
	}
}

template class Uniform<float, 1>;
template class Uniform<Vector3f, 1>;
template class Uniform<Vector2f, 1>;
template class Uniform<Texture, 1>;
