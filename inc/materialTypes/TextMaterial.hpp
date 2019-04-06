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

enum eAlignmentType {AlignLeft, AlignCenter, AlignRight};

class Text : public MaterialBase
{
protected:
	Vector3f 				color;

	Vector2f				offset;
	Vector2f				alignmentOffset;
	Vector2f 				cachedOffset;

	SharedPtr<font_data> 	our_font;
	char 					text[256];

	eAlignmentType 			alignmentType;


	mutex mut;

	float textWidthPx;

public:
	Text()
	{
		color = Vector3f(1.0, 1.0, 1.0);
		offset = Vector2f(0.0, 0.0);
		cachedOffset = Vector2f(0.0, 0.0);
		alignmentOffset = Vector2f(0.0, 0.0);
		alignmentType = AlignLeft;
	}

	void Init(GameObject & _go)
	{
		go = &_go;
	};


	void setFont(const char * path, int size);
	void setOffset(const Vector2f & _offset)
	{
		offset = _offset;
		cachedOffset = offset + alignmentOffset;
	}
	void setColor(const Vector3f & _color)
	{
		color = _color;
	}	
	void setAlignment(eAlignmentType _aligment)
	{
		alignmentType = _aligment;

		switch(_aligment)
		{
			case AlignLeft:
				alignmentOffset = Vector2f(0.0f, 0.0f);
				break;
			case AlignCenter:
				alignmentOffset = Vector2f(-textWidthPx * 0.5f, 0.0f);
				break;
			case AlignRight:
				alignmentOffset = Vector2f(-textWidthPx, 0.0f);
				break;
		}

		cachedOffset = offset + alignmentOffset;
	}

	void setText_ThSafe(const char * fmt, ...);


	void OnAwake();

	void Update(float deltaTime){};

	virtual void Render();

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