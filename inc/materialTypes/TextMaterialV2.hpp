#ifndef H_TEXTV2
#define H_TEXTV2
#include <mutex>
#include "MaterialBase.hpp"
#include "FontData.hpp"
//Using the STL exception library increases the
//chances that someone else using our code will corretly
//catch any exceptions that we throw.
#include <stdexcept>


using std::mutex;


class TextV2 : public MaterialBase
{
	SharedPtr<Shader> 		m_shader;
protected:
	Vector3f 				color;

	Vector2f				offset;
	Vector2f				alignmentOffset;
	Vector2f 				cachedOffset;

	SharedPtr<font_data> 	our_font;
	char 					text[256];



	mutex mut;

	float textWidthPx;

	float f_blendValue = 1.0f;

public:
	TextV2()
	{
		color = Vector3f(1.0, 1.0, 1.0);
		offset = Vector2f(0.0, 0.0);
		cachedOffset = Vector2f(0.0, 0.0);
		alignmentOffset = Vector2f(0.0, 0.0);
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