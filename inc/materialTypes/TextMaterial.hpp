#ifndef H_TEXT
#define H_TEXT
#include <mutex>
#include "MaterialBase.hpp"
#include "FontData.hpp"
//Using the STL exception library increases the
//chances that someone else using our code will corretly
//catch any exceptions that we throw.
#include <stdexcept>


using std::mutex;

//enum eAlignmentType {AlignLeft, AlignCenter, AlignRight};

class Text_DEPRECATED : public MaterialBase
{
protected:
	Vector3f 				color;

	Vector2f				offset;
	Vector2f				alignmentOffset;
	Vector2f 				cachedOffset;

	SharedPtr<font_data> 	our_font;
	char 					text[256];

	//eAlignmentType 			alignmentType;


	mutex mut;

	float textWidthPx;

	float f_blendValue = 1.0f;

public:
	Text_DEPRECATED()
	{
		color = Vector3f(1.0, 1.0, 1.0);
		offset = Vector2f(0.0, 0.0);
		cachedOffset = Vector2f(0.0, 0.0);
		alignmentOffset = Vector2f(0.0, 0.0);
		//alignmentType = AlignLeft;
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
	/*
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
	*/

	void setText_ThSafe(const char * fmt, ...);


	void OnAwake();

	void Update(float deltaTime){};

	virtual void Render();

	float GetTextWidth()
	{
		return textWidthPx;
	}


	void SetBlendValue(float blend);
};


#endif