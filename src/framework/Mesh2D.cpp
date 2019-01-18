#include "Mesh2D.hpp"
#ifdef __APPLE__
#include <OpenGL/OpenGL.h>
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif


Mesh2D::Mesh2D()
{
	{
		Vector2f tmp[] = 
		{
			Vector2f(0.5f, 0.5f),		// 0
			Vector2f(-0.5f, 0.5f),		// 1
			Vector2f(-0.5f, -0.5f),		// 2
			Vector2f(0.5f, -0.5f),		// 3
		};

		Vertecies = new Vector2f[4];

		memcpy(Vertecies, tmp, sizeof(Vector2f)*4);

		VerteciesCount = 4;
	}
	{
		int tmp[] = 
		{
			0, 1, 2,
			0, 2, 3
		};

		Triangles = new int[6];

		memcpy(Triangles, tmp, sizeof(int)*6);

		TrianglesCount = 6;
	} 
	{
		Vector2f tmp[] = 
		{
			Vector2f(1.0f, 0.0f),		// 0
			Vector2f(0.0f, 0.0f),		// 1
			Vector2f(0.0f, 1.0f),		// 2
			Vector2f(0.0f, 0.0f),		// 3
		};
		
		UVs = new Vector2f[4];

		memcpy(UVs, tmp, sizeof(Vector2f)*4);

		UVsCount = 4;
	}
}
Mesh2D::Mesh2D(float stopX, float stopY)
{
	{
		Vector2f tmp[] = 
		{
			Vector2f(0.0, 0.0),		// 0
			Vector2f(stopX, 0.0),		// 1
			Vector2f(stopX, stopY),			// 2
			Vector2f(0.0, stopY),		// 3
		};

		Vertecies = new Vector2f[4];

		memcpy(Vertecies, tmp, sizeof(Vector2f)*4);

		VerteciesCount = 4;
	}
	{
		int tmp[] = 
		{
			0, 1, 2,
			0, 2, 3
		};

		Triangles = new int[6];

		memcpy(Triangles, tmp, sizeof(int)*6);

		TrianglesCount = 6;
	} 
	{
		Vector2f tmp[] = 
		{
			Vector2f(0.0f, 1.0f),		// 0
			Vector2f(1.0f, 1.0f),		// 1
			Vector2f(1.0f, 0.0f),		// 2
			Vector2f(0.0f, 0.0f),		// 3
		};
		
		UVs = new Vector2f[4];

		memcpy(UVs, tmp, sizeof(Vector2f)*4);

		UVsCount = 4;
	}
}

Mesh2D::Mesh2D(const Mesh2D & m)
{
	Vertecies = new Vector2f[m.VerteciesCount];
	UVs = new Vector2f[m.UVsCount];
	Triangles = new int[m.TrianglesCount];

	VerteciesCount = m.VerteciesCount;
	UVsCount = m.UVsCount;
	TrianglesCount = m.TrianglesCount;

	memcpy(Vertecies, m.Vertecies, sizeof(Vector2f) * VerteciesCount);
	memcpy(UVs, m.UVs, sizeof(Vector2f) * UVsCount);
	memcpy(Triangles, m.Triangles, sizeof(int) * TrianglesCount);
}
Mesh2D::~Mesh2D()
{
	delete this->Vertecies;
	delete this->Triangles;
}


void Mesh2D::Print()
{
	Vector2f* Vertex;

	std::cout<<"\n VerteciesCount: "<< VerteciesCount <<" TrianglesCount: "<< TrianglesCount;
	std::cout<<"\n"<<std::fflush;

	for(int i=0; i<TrianglesCount; i+=3)
	{
		Vertex = Vertecies + Triangles[i];
		std::cout<<"\n " << Triangles[i] << " X:" << Vertex->x << " Y: " << Vertex->y;

		Vertex = Vertecies + Triangles[i+1];
		std::cout<<"\n " << Triangles[i+1] << " X:" << Vertex->x << " Y: " << Vertex->y;

		Vertex = Vertecies + Triangles[i+2];
		std::cout<<"\n " << Triangles[i+2] << " X:" << Vertex->x << " Y: " << Vertex->y;

	}
	std::cout<<"\nEndOfPrint"<<std::fflush;
}

