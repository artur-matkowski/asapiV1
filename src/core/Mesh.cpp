#include "Mesh.hpp"

#ifdef __APPLE__
#include <OpenGL/OpenGL.h>
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

Mesh::Mesh()
{
	
}

Mesh::Mesh(const Mesh& m)
{
	Vertecies = new Vector3f[m.VerteciesCount];
	Normals = new Vector3f[m.NormalsCount];
	Triangles = new int[m.TrianglesCount];
	TriangleNormals = new int[m.TrianglesCount];

	VerteciesCount = m.VerteciesCount;
	NormalsCount = m.NormalsCount;
	UVsCount = m.UVsCount;
	TrianglesCount = m.TrianglesCount;

	memcpy(Vertecies, m.Vertecies, sizeof(Vector3f) * VerteciesCount);
	memcpy(Normals, m.Normals, sizeof(Vector3f) * NormalsCount);
	memcpy(UVs, m.UVs, sizeof(Vector2f) * TrianglesCount);
	memcpy(Triangles, m.Triangles, sizeof(int) * TrianglesCount);
	memcpy(TriangleNormals, m.TriangleNormals, sizeof(int) * TrianglesCount);
}

Mesh::~Mesh()
{
	if(this->Vertecies!=0)
		delete this->Vertecies;
	
	if(this->Normals!=0)
		delete this->Normals;

	if(this->Triangles!=0)
		delete this->Triangles;
}

void Mesh::Print()
{
	Vector3f* Vertex;

	std::cout<<"\n VerteciesCount: "<< VerteciesCount <<" NormalsCount: "<< NormalsCount <<" TrianglesCount: "<< TrianglesCount;
	std::cout<<"\n"<<std::fflush;

	for(int i=0; i<TrianglesCount; i+=3)
	{
		Vertex = Vertecies + Triangles[i];
		std::cout<<"\n " << Triangles[i] << " X:" << Vertex->x << " Y: " << Vertex->y << " Z: " << Vertex->z;

		Vertex = Vertecies + Triangles[i+1];
		std::cout<<"\n " << Triangles[i+1] << " X:" << Vertex->x << " Y: " << Vertex->y << " Z: " << Vertex->z;

		Vertex = Vertecies + Triangles[i+2];
		std::cout<<"\n " << Triangles[i+2] << " X:" << Vertex->x << " Y: " << Vertex->y << " Z: " << Vertex->z;

	}
	std::cout<<"\nEndOfPrint"<<std::fflush;
}

