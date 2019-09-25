#ifndef H_ShaderUniformBase
#define H_ShaderUniformBase
#include <string>
#include <string.h>
#include "OpenGL.hpp"
#include "SharedPtr.hpp"
#include "Texture.hpp"

#include "LOG.hpp"

using std::string;

class UniformBase
{
protected:
	GLuint m_shaderProgram;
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

	void SetUniform(const T& value, int arreyPosition = 0);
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
		m_shaderProgram = _shaderProgramID;
		glUseProgram(m_shaderProgram);
		location = glGetUniformLocation(_shaderProgramID, _name.c_str());
		LOG_DEBUG("Uniform initialization shader:%s programID:%d UniformLocation:%d", _name.c_str(), _shaderProgramID, location);
	}
	~Uniform()
	{
	}

	inline void SetUniform(const SharedPtr<Texture>& value, GLenum activeTextureUnit)
	{
		val = value;

		glActiveTexture(GL_TEXTURE0 + activeTextureUnit);

		val->BindTexture();
		
	    glUniform1i(location, activeTextureUnit);
	}

	inline void SendUniform(GLenum activeTextureUnit)
	{
		glActiveTexture(GL_TEXTURE0 + activeTextureUnit);

		val->BindTexture();
		
	    glUniform1i(location, activeTextureUnit);
	}

	inline SharedPtr<Texture> GetTexture()
	{
		return val;
	}
};

#endif
