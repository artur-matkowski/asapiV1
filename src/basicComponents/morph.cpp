#include "morph.hpp"
#include "AdditionalMathFunctions.hpp"

void Morph::OnAttach(GameObject & _go)
{
	go = &_go;
}

void Morph::Update(float deltaTime)
{

}


void Morph::SetMorph0(const Mesh & mesh)
{
	morph0 = mesh;
}

void Morph::SetMorph1(const Mesh & mesh)
{
	morph1 = mesh;
}

void Morph::SetTargetMorph(Mesh * mesh)
{
	target = mesh;
}

Vector3f lerp(Vector3f & val1, Vector3f & val2, float part)
{
	return Vector3f(lerp(val1.x, val2.x, part), lerp(val1.y, val2.y, part), lerp(val1.z, val2.z, part));
}

Vector2f lerp(Vector2f & val1, Vector2f & val2, float part)
{
	return Vector2f(lerp(val1.x, val2.x, part), lerp(val1.y, val2.y, part));
}

void Morph::DoMorph(float part)
{
	int i=0;

	for(; i<target->VerteciesCount; ++i)
	{
		target->Vertecies[i] = lerp(morph0.Vertecies[i], morph1.Vertecies[i], part);
	}


	for(i=0; i<target->NormalsCount; ++i)
	{
		target->Normals[i] = lerp(morph0.Normals[i], morph1.Normals[i], part);
	}


	for(i=0; i<target->UVsCount; ++i)
	{
		target->UVs[i] = lerp(morph0.UVs[i], morph1.UVs[i], part);
	}
}