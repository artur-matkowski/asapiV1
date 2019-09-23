#ifndef H_ShaderUniformBase
#define H_ShaderUniformBase
#include <string>
#include <string.h>
#include "OpenGL.hpp"
#include "SharedPtr.hpp"
#include "Texture.hpp"

using std::string;

class UniformBase
{
public:
	UniformBase(GLuint _shaderProgramID, const string& _name){};
	~UniformBase(){};
};

template<typename T, int size>
class Uniform: public UniformBase
{
	T val[size];
	GLint location;

public:
	Uniform(GLuint _shaderProgramID, const string& _name);
	~Uniform();

	inline void SetUniform(const T& value, int arreyPosition = 0)
	{
		LOG_WARNING("No valid glUniform overload for specified types", 0);
	}
};


template<>
class Uniform<Texture, 1>: public UniformBase
{
	SharedPtr<Texture> val;
	GLint location;

public:
	Uniform(GLuint _shaderProgramID, const string& _name)
		:UniformBase(_shaderProgramID, _name)
	{
		location = glGetUniformLocation(_shaderProgramID, _name.c_str());
	}
	~Uniform()
	{
	}

	inline void SetUniform(const SharedPtr<Texture>& value, GLenum activeTextureUnit)
	{
		val = value;

	    glUniform1i(location, activeTextureUnit);

		glActiveTexture(activeTextureUnit);
		val->BindTexture();
	}

	inline void SendUniform(GLenum activeTextureUnit)
	{
	    glUniform1i(location, activeTextureUnit);

		glActiveTexture(activeTextureUnit);
		val->BindTexture();
	}

	inline SharedPtr<Texture> GetTexture()
	{
		return val;
	}
};

#endif
