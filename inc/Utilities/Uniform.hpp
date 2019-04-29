#ifndef H_ShaderUniformBase
#define H_ShaderUniformBase
#include <string>
#include "OpenGL.hpp"

using std::string;

class UniformBase
{

};

template<typename T, int size>
class Uniform
{
	char* uniformName = 0;
	T val[size];

public:
	Uniform(const string&);
	~Uniform();

	void SetUniform(const T& value, int arreyPosition = 0);
	void glUniform();

	T& operator[](int i);
};

#endif
