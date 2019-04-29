#ifndef H_ShaderUniformBase
#define H_ShaderUniformBase
#include <string>
#include "OpenGL.hpp"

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

#endif
