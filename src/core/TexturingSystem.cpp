#include "TexturingSystem.hpp"


TexturingSystem* TexturingSystem::GetInstance()
{
	static TexturingSystem* ptr = new TexturingSystem();
	return ptr;
}

