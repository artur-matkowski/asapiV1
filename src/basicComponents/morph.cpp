#include "morph.hpp"

void Morph::SetMorph0(Mesh & mesh)
{
	morph0 = mesh;
}

void Morph::SetMorph1(Mesh & mesh)
{
	morph1 = mesh;
}

void Morph::SetTargetMorph(Mesh * mesh)
{
	target = mesh;
}

void Morph::DoMorph(float part)
{
	//TODO
}