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
protected:
	char* uniformName = 0;
public:
	virtual void glUniform(uint shaderProgramID) = 0;

	char* GetName()
	{
		return uniformName;
	}
};

template<typename T, int size>
class Uniform: public UniformBase
{
	T val[size];

public:
	Uniform(const string&);
	~Uniform();

	void SetUniform(const T& value, int arreyPosition = 0);
	void glUniform(uint shaderProgramID);

	T& operator[](int i);
};


class UniformTexture
{
	SharedPtr<Texture> val;
	char* uniformName = 0;

public:
	UniformTexture(const string& str)
	{
		uniformName = new char[str.size()];
		strcpy(uniformName, str.c_str());
	}
	~UniformTexture()
	{
		if(uniformName!=0)
			delete uniformName;
	}

	void SetUniform(const SharedPtr<Texture>& value)
	{
		val = value;
	}

	void glUniform(uint shaderProgramID, GLenum activeTextureUnit)
	{
	    glUniform1i(glGetUniformLocation(shaderProgramID, uniformName), activeTextureUnit);

		glActiveTexture(activeTextureUnit);
		val->BindTexture();
	}

	SharedPtr<Texture>& GetUniform()
	{
		return val;
	}
};

#endif
