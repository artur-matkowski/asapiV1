#ifndef H_SLIDER
#define H_SLIDER
#include "GameObject.hpp"
#include "morph.hpp"
#include "OGLE.hpp"

class Slider: public ComponentBase
{
protected:
	Morph* morpher4fill;
	float fill = 0.0f;


};

#endif