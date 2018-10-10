#include "Mesh.hpp"
#include "string.h"

#ifdef __APPLE__
#include <OpenGL/OpenGL.h>
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

Mesh::Mesh()
{
	{
		Vector3f tmp[] = 
		{
			Vector3f(0.5f, 0.5f, 0.5f),		// 0
			Vector3f(0.5f, 0.5f, -0.5f),	// 1
			Vector3f(0.5f, -0.5f, -0.5f),	// 2
			Vector3f(0.5f, -0.5f, 0.5f),	// 3

			Vector3f(-0.5f, 0.5f, 0.5f),	// 4
			Vector3f(-0.5f, 0.5f, -0.5f),	// 5
			Vector3f(-0.5f, -0.5f, -0.5f),	// 6
			Vector3f(-0.5f, -0.5f, 0.5f)	// 7
		};

		this->Vertecies = new Vector3f[8];

		memcpy(this->Vertecies, tmp, sizeof(Vector3f)*8);

		this->VerteciesCount = 8;
	}
	{
		int tmp[] = 
		{
			0, 1, 2,
			1, 2, 3,
			
			4, 5, 6,
			5, 6, 7,
			
			0, 1, 4, 
			1, 4, 5,

			2, 3, 6,
			3, 6, 7,

			0, 3, 4,
			3, 4, 7,

			1, 2, 5,
			2, 5, 6
		};

		this->Triangles = new int[36];

		memcpy(this->Triangles, tmp, sizeof(int)*36);

		this->TrianglesCount = 36;
	} 


}

void Mesh::Render()
{
	Vector3f* Vertex;

	for(int i=0; i<TrianglesCount; i+=3)
	{
		Vertex = Vertecies + Triangles[i];
		glVertex3f(Vertex->x, Vertex->y, Vertex->z);

		Vertex = Vertecies + Triangles[i+1];
		glVertex3f(Vertex->x, Vertex->y, Vertex->z);

		Vertex = Vertecies + Triangles[i+2];
		glVertex3f(Vertex->x, Vertex->y, Vertex->z);

	}
}

void Mesh::Print()
{
	Vector3f* Vertex;

	for(int i=0; i<TrianglesCount; i+=3)
	{
		Vertex = Vertecies + Triangles[i];
		std::cout<<"\n " << Triangles[i] << " X:" << Vertex->x << " Y: " << Vertex->y << " Z: " << Vertex->z;

		Vertex = Vertecies + Triangles[i+1];
		std::cout<<"\n " << Triangles[i+1] << " X:" << Vertex->x << " Y: " << Vertex->y << " Z: " << Vertex->z;

		Vertex = Vertecies + Triangles[i+2];
		std::cout<<"\n " << Triangles[i+2] << " X:" << Vertex->x << " Y: " << Vertex->y << " Z: " << Vertex->z;

	}
}