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

Mesh::~Mesh()
{
	delete this->Vertecies;
	delete this->Normals;
	delete this->Triangles;
}

void Mesh::Render(Transformation & transform)
{
	glTranslatef(transform.Position().x, transform.Position().y, transform.Position().z); 
	glRotatef(transform.Rotation().y, 0.0f, 1.0f, 0.0f);
	glRotatef(transform.Rotation().x, 1.0f, 0.0f, 0.0f);
	glRotatef(transform.Rotation().z, 0.0f, 0.0f, 1.0f);

	Vector3f* Vertex;
	
	glBegin(GL_TRIANGLES);
	
	for(int i=0; i<TrianglesCount; i+=3)
	{
		Vertex = Vertecies + Triangles[i];
		glVertex3f(Vertex->x, Vertex->y, Vertex->z);

		Vertex = Vertecies + Triangles[i+1];
		glVertex3f(Vertex->x, Vertex->y, Vertex->z);

		Vertex = Vertecies + Triangles[i+2];
		glVertex3f(Vertex->x, Vertex->y, Vertex->z);
	}

	glEnd();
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

