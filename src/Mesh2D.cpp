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
}
Mesh2D::Mesh2D(float startX, float stopX, float startY, float stopY)
{
	{
		Vector2f tmp[] = 
		{
			Vector2f(startX, startY),		// 0
			Vector2f(stopX, startY),		// 1
			Vector2f(stopX, stopY),			// 2
			Vector2f(startX, stopY),		// 3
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
}

Mesh2D::~Mesh2D()
{
	delete this->Vertecies;
	delete this->Triangles;
}

void Mesh2D::Render2D(Transformation & transform)
{
	glTranslatef(transform.Position().x, transform.Position().y, -5.0); 
	//glRotatef(transform.Rotation().y, 0.0f, 1.0f, 0.0f);
	//glRotatef(transform.Rotation().x, 1.0f, 0.0f, 0.0f);

	Vector2f* Vertex;
	
	glBegin(GL_TRIANGLES);
	//glColor3f(1.0f, 0.0f, 0.0f); // Red
	
	for(int i=0; i<TrianglesCount; i+=3)
	{
		Vertex = Vertecies + Triangles[i];
		glVertex2f(Vertex->x, Vertex->y);

		Vertex = Vertecies + Triangles[i+1];
		glVertex2f(Vertex->x, Vertex->y);

		Vertex = Vertecies + Triangles[i+2];
		glVertex2f(Vertex->x, Vertex->y);
	}
/*
	for(int i=0; i<TrianglesCount; i+=3)
	{
		Vertex = Vertecies + Triangles[i];
		glVertex3f(Vertex->x, Vertex->y, 0.0f);

		Vertex = Vertecies + Triangles[i+1];
		glVertex3f(Vertex->x, Vertex->y, 0.0f);

		Vertex = Vertecies + Triangles[i+2];
		glVertex3f(Vertex->x, Vertex->y, 0.0f);
	}
*/
	glEnd();

	//Print();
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

