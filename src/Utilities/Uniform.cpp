#include "Uniform.hpp"
#include "LOG.hpp"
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
void Uniform<T, size>::glUniform()
{
	LOG_WARNING("No valid glUniform overload for specified types", 0);
}