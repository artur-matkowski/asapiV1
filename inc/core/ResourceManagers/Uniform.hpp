#ifndef H_ShaderUniformBase
#define H_ShaderUniformBase
#include <string>
#include <string.h>
#include <math.h>
#include "OpenGL.hpp"
#include "SharedPtr.hpp"
#include "Texture.hpp"
#include "TextureStream.hpp"
#include "Types.hpp"
#include "Log.hpp"
#include "Profiler.hpp"


#define POSITION_UNIFORM_NAME				"og_Position"
#define POSITION_UNIFORM_LOCATION			0

#define TEXCOORD0_UNIFORM_NAME				"og_TexCoord0"
#define TEXCOORD0_UNIFORM_LOCATION			1

#define MODELVIEWMATRIX_UNIFORM_NAME		"og_ModelViewMatrix"
#define MODELVIEWMATRIX_UNIFORM_LOCATION	2

#define PROJECTIONMATRIX_UNIFORM_NAME		"og_ProjectionMatrix"
#define PROJECTIONMATRIX_UNIFORM_LOCATION	7
/*
#define _UNIFORM_NAME		""
#define _UNIFORM_LOCATION	0
*/
using std::string;

#define PRECISION 0.0001f

class UniformBase
{
protected:
	GLuint m_shaderProgram;
	GLint location;
public:
	UniformBase(GLuint _shaderProgramID, const string& _name, const string& shaderName){};
	~UniformBase(){};

	GLint GetLocation()
	{
		return location;
	}
};


template<typename T, int size>
class Uniform: public UniformBase
{
	T val[size];


public:
	Uniform(GLuint _shaderProgramID, const string& _name, const string& shaderName)
		:UniformBase(_shaderProgramID, _name, shaderName)
	{
		/*
		m_shaderProgram = _shaderProgramID;
		glUseProgram(m_shaderProgram);
		location = glGetUniformLocation(_shaderProgramID, _name.c_str());
		if(location<0)
		{
			LOG_ERROR("Can not determine uniform location shader:%s uniform name:%s", shaderName.c_str(), _name.c_str());
		}
		*/
		Debug::Trace(DebugLevel::WARNING) << "Shader uniform type for uniform " << _name << " in shader " << shaderName << ", not suported" << std::endl;
		//LOG_DEBUG("Uniform initialization shader:%s programID:%d UniformLocation:%d", _name.c_str(), _shaderProgramID, location);
	}
	~Uniform(){};


	inline void SetUniform(const T* value)
	{
		Debug::Trace(DebugLevel::ERROR) << "No valid glUniform overload for specified types" << std::endl;
	};
	inline void SetUniform(const T& value)
	{
		Debug::Trace(DebugLevel::ERROR) << "No valid glUniform overload for specified types" << std::endl;
	};
};


template<>
class Uniform<float, 1>: public UniformBase
{
	float val[1];


public:
	Uniform(GLuint _shaderProgramID, const string& _name, const string& shaderName)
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
	~Uniform(){};


	inline void SetUniform(const float& value)
	{
	    if( fabs(val[0]-value) > PRECISION )
		{
			UNIFORMUPDATE();
			//LOG_DEBUG("UPDATING Uniform float prev:%.6f new:%.6f diff:%.6f", val[0], value, val[0]-value);
			val[0] = value;
			glUniform1f(location, this->val[0]);
		}
	};
};


template<>
class Uniform<float, 16>: public UniformBase
{
	float val[16];


public:
	Uniform(GLuint _shaderProgramID, const string& _name, const string& shaderName)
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
	~Uniform(){};


	inline void SetUniform(const float* value)
	{
	    /*
		float diff = 0.0f;
		for(int i=0; i<16; ++i)
		{
			diff += fabs(val[i]-value[i]);
		}

	    if( diff > PRECISION )*/
		{
			UNIFORMUPDATE();
			/*
			for(int i=0; i<16; ++i)
			{
				val[i] = value[i];
			}*/
			glUniformMatrix4fv(location, 1, GL_FALSE, value);
		}
	};
};


template<>
class Uniform<Vector3f, 1>: public UniformBase
{
	Vector3f val[1];


public:
	Uniform(GLuint _shaderProgramID, const string& _name, const string& shaderName)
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
	~Uniform(){};


	inline void SetUniform(const Vector3f& value)
	{
	    if( glm::distance( val[0], value) > PRECISION )
		{
			UNIFORMUPDATE();
			//LOG_DEBUG("UPDATING Uniform Vector3f", 0);
			val[0] = value;
			glUniform3fv(location, 1, (float*)this->val);
		}
	};
};


template<>
class Uniform<Vector4f, 1>: public UniformBase
{
	Vector4f val[1];


public:
	Uniform(GLuint _shaderProgramID, const string& _name, const string& shaderName)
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
	~Uniform(){};


	inline void SetUniform(const Vector4f& value)
	{
	    if( glm::distance( val[0], value) > PRECISION )
		{
			UNIFORMUPDATE();
			//LOG_DEBUG("UPDATING Uniform Vector3f", 0);
			val[0] = value;
			glUniform4fv(location, 1, (float*)this->val);
		}
	};
};



template<>
class Uniform<Vector2f, 1>: public UniformBase
{
	Vector2f val[1];


public:
	Uniform(GLuint _shaderProgramID, const string& _name, const string& shaderName)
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
	~Uniform(){};


	inline void SetUniform(const Vector2f& value)
	{
	    if( glm::distance( val[0], value) > PRECISION )
		{
			UNIFORMUPDATE();
			//LOG_DEBUG("UPDATING Uniform Vector2f", 0);
			val[0] = value;
			glUniform2fv(location, 1, (float*)this->val);
		}
	};
};


template<>
class Uniform<Texture, 1>: public UniformBase
{
	SharedPtr<Texture> val;

public:
	Uniform(GLuint _shaderProgramID, const string& _name, const string& shaderName)
	:UniformBase(_shaderProgramID, _name, shaderName)
	{
		m_shaderProgram = _shaderProgramID;
		glUseProgram(m_shaderProgram);
		location = glGetUniformLocation(_shaderProgramID, _name.c_str());
		if(location<0)
		{
			Debug::Trace(DebugLevel::ERROR) << "Can not determine uniform location shader:"<< shaderName <<" uniform name:"<< _name <<"" << std::endl;
		}
		//LOG_DEBUG("Uniform initialization shader:%s programID:%d UniformLocation:%d", _name.c_str(), _shaderProgramID, location);
	}
	~Uniform(){};

	inline void SetUniform(const SharedPtr<Texture>& value, GLenum activeTextureUnit)
	{
		val = value;

		glActiveTexture(GL_TEXTURE0 + activeTextureUnit);

		val->BindTexture();
		
	    glUniform1i(location, activeTextureUnit);

	    TEXTURESWITCH();
		UNIFORMUPDATE();
	}

	inline void SendUniform(GLenum activeTextureUnit)
	{
		glActiveTexture(GL_TEXTURE0 + activeTextureUnit);

		val->BindTexture();
		
	    glUniform1i(location, activeTextureUnit);
	    
	    TEXTURESWITCH();
		UNIFORMUPDATE();
	}

	inline SharedPtr<Texture> GetTexture()
	{
		return val;
	}
};


template<>
class Uniform<TextureStream, 1>: public UniformBase
{
	SharedPtr<TextureStream> val;

public:
	Uniform(GLuint _shaderProgramID, const string& _name, const string& shaderName)
	:UniformBase(_shaderProgramID, _name, shaderName)
	{
		m_shaderProgram = _shaderProgramID;
		glUseProgram(m_shaderProgram);
		location = glGetUniformLocation(_shaderProgramID, _name.c_str());
		if(location<0)
		{
			Debug::Trace(DebugLevel::ERROR) << "Can not determine uniform location shader:"<< shaderName <<" uniform name:"<< _name <<"" << std::endl;
		}
		//LOG_DEBUG("Uniform initialization shader:%s programID:%d UniformLocation:%d", _name.c_str(), _shaderProgramID, location);
	}
	~Uniform(){};

	inline void SetUniform(const SharedPtr<TextureStream>& value, GLenum activeTextureUnit)
	{
		val = value;

		glActiveTexture(GL_TEXTURE0 + activeTextureUnit);

		val->BindTexture();
		
	    glUniform1i(location, activeTextureUnit);

	    TEXTURESWITCH();
		UNIFORMUPDATE();
	}

	inline void SendUniform(GLenum activeTextureUnit)
	{
		glActiveTexture(GL_TEXTURE0 + activeTextureUnit);

		val->BindTexture();
		
	    glUniform1i(location, activeTextureUnit);
	    
	    TEXTURESWITCH();
		UNIFORMUPDATE();
	}

	inline SharedPtr<TextureStream> GetTexture()
	{
		return val;
	}
};

#endif
