#ifndef H_TEXT
#define H_TEXT
#include <mutex>
#include "MaterialBase.hpp"
#include "SharedPtr.hpp"
#include "FontData.hpp"
//Using the STL exception library increases the
//chances that someone else using our code will corretly
//catch any exceptions that we throw.
#include <stdexcept>


using std::mutex;

class Text : public MaterialBase
{
protected:
	Vector3f 				color;
	Vector2f				offset;
	SharedPtr<font_data> 	our_font;
	char 					text[256];

	mutex mut;

	float textWidthPx;

public:
	Text()
	{
		color = Vector3f(1.0, 1.0, 1.0);
		offset = Vector2f(0.0, 0.0);
	}

	void Init(GameObject & _go)
	{
		go = &_go;
	};


	void setFont(const char * path, int size);
	void setOffset(const Vector2f & _offset)
	{
		offset = _offset;
	}
	void setColor(const Vector3f & _color)
	{
		color = _color;
	}

	void setText_ThSafe(const char * fmt, ...);



	void Update(float deltaTime){};

	virtual void Render()
	{

		m_shaderProgram->ResetShaderProgram();

		glPushMatrix();
		glScalef(1.0, -1.0, 1.0);	
		
		glColor3f(color.x, color.y, color.z);
		mut.lock();
		textWidthPx = print(*our_font, offset.x, offset.y, text);
		mut.unlock();
		glPopMatrix();
	};

	float GetTextWidth()
	{
		return textWidthPx;
	}
};

class TextDS : public Text
{
protected:
	Vector3f 				colorDS;
	Vector2f				offsetDS;
	SharedPtr<font_data> 	our_fontDS;

public:
	TextDS()
	{
		color = Vector3f(1.0, 1.0, 1.0);
		offset = Vector2f(0.0, 0.0);


		colorDS = Vector3f(0.0, 0.0, 0.0);
		offsetDS = Vector2f(3.0, 3.0);
	}

	void setFontDS(const char * path, int size);
	void setOffsetDS(const Vector2f & _offset)
	{
		offsetDS = _offset;
	}
	void setColorDS(const Vector3f & _color)
	{
		colorDS = _color;
	}



	void Update(float deltaTime){};


	void Render()
	{
		m_shaderProgram->ResetShaderProgram();

		glPushMatrix();
		glScalef(1.0, -1.0, 1.0);	

		glColor3f(m_opacity * m_maskColor.x * colorDS.x
			, m_opacity * m_maskColor.y * colorDS.y
			, m_opacity * m_maskColor.z * colorDS.z);
		textWidthPx = print(*our_fontDS, offsetDS.x+offset.x, offsetDS.y+offset.y, text);

		glColor3f(m_opacity * m_maskColor.x * color.x
			, m_opacity * m_maskColor.y * color.y
			, m_opacity * m_maskColor.z * color.z);
		print(*our_font, offset.x, offset.y, text);
		glPopMatrix();
	};
};

#endif