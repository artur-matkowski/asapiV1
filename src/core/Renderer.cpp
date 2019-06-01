#include "Renderer.hpp"
#include "OgleSystems.hpp"

#include "glm/gtx/string_cast.hpp"
#include <iostream>

#define RENDER_COLIDERS

Renderer::Renderer(float width, float height)
	:m_height(height)
	,m_width(width)
{

}

void glRenderTriangles3D(Mesh* mesh)
{
	Vector3f *Vertex, *Normal;
	Vector3f color = Vector3f(1.0, 1.0, 1.0); 	//TODO move to materials when implementing 3D materials
	
	glBegin(GL_TRIANGLES);
	glColor3f(color.x, color.y, color.z);

	if(mesh->NormalsCount==0)
	{
		for(int i=0; i<mesh->TrianglesCount; i+=3)
		{
			Vertex = mesh->Vertecies + mesh->Triangles[i];
			glVertex3f(Vertex->x, Vertex->y, Vertex->z);

			Vertex = mesh->Vertecies + mesh->Triangles[i+1];
			glVertex3f(Vertex->x, Vertex->y, Vertex->z);

			Vertex = mesh->Vertecies + mesh->Triangles[i+2];
			glVertex3f(Vertex->x, Vertex->y, Vertex->z);
		}	
	}
	else
	{
		for(int i=0; i<mesh->TrianglesCount; i+=3)
		{
			Normal = mesh->Normals + mesh->TriangleNormals[i];
			glNormal3f(Normal->x, Normal->y, Normal->z);
			Vertex = mesh->Vertecies + mesh->Triangles[i];
			glVertex3f(Vertex->x, Vertex->y, Vertex->z);


			Normal = mesh->Normals + mesh->TriangleNormals[i+1];
			glNormal3f(Normal->x, Normal->y, Normal->z);
			Vertex = mesh->Vertecies + mesh->Triangles[i+1];
			glVertex3f(Vertex->x, Vertex->y, Vertex->z);


			Normal = mesh->Normals + mesh->TriangleNormals[i+2];
			glNormal3f(Normal->x, Normal->y, Normal->z);
			Vertex = mesh->Vertecies + mesh->Triangles[i+2];
			glVertex3f(Vertex->x, Vertex->y, Vertex->z);
		}
	}
	
	glEnd();
}

void Render3Dgo(GameObject & go)
{
	Mesh* mesh = (Mesh*)go.GetMesh();

	if(mesh!=0)
	{
		Transformation &transform = go.GetTransformation();

		glTranslatef(transform.Position().x, transform.Position().y, transform.Position().z); 
		glRotatef(transform.Rotation().y, 0.0f, 1.0f, 0.0f);
		glRotatef(transform.Rotation().x, 1.0f, 0.0f, 0.0f);
		glRotatef(transform.Rotation().z, 0.0f, 0.0f, 1.0f);

		glPushMatrix();
		if(mesh!=0 && go.IsActive())
			glRenderTriangles3D(mesh);

		for(int i=0; i<go.GetChildCount(); ++i)
		{
			glPushMatrix();
			Render3Dgo(*go.GetChild(i));
			glPopMatrix();
		}
		glPopMatrix(); 
	}
}
void Renderer::Render3D(GameObject & go)
{
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective( 45.0f, (GLfloat)m_width/(GLfloat)m_height, 1, 200);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	Render3Dgo(go);
}

void glRenderTriangles2D(Mesh* mesh, Vector3f color, Texture* texture = 0)
{
	Vector3f *Vertex;
	Vector2f *UVs;

	if(texture!=0)
	{
		glEnable(GL_TEXTURE_2D);

		texture->BindTexture();

		glColor3f(color.x, color.y, color.z);
		glBegin(GL_TRIANGLES);

		glNormal3f(0.0, 0.0, 1.0);

		for(int i=0; i<mesh->TrianglesCount; i+=3)
		{
			Vertex = mesh->Vertecies + mesh->Triangles[i];
			UVs = mesh->UVs + mesh->Triangles[i];
			glTexCoord2f(UVs->x, UVs->y);
			glVertex2f(Vertex->x, Vertex->y);

			Vertex = mesh->Vertecies + mesh->Triangles[i+1];
			UVs = mesh->UVs + mesh->Triangles[i+1];
			glTexCoord2f(UVs->x, UVs->y);
			glVertex2f(Vertex->x, Vertex->y);

			Vertex = mesh->Vertecies + mesh->Triangles[i+2];
			UVs = mesh->UVs + mesh->Triangles[i+2];
			glTexCoord2f(UVs->x, UVs->y);
			glVertex2f(Vertex->x, Vertex->y);
		}
		glEnd();

		glDisable(GL_BLEND);
		glDisable(GL_TEXTURE_2D);
	}
	else
	{

		glColor3f(color.x, color.y, color.z);
		glBegin(GL_TRIANGLES);

		glNormal3f(0.0, 0.0, 1.0);

		for(int i=0; i<mesh->TrianglesCount; i+=3)
		{
			Vertex = mesh->Vertecies + mesh->Triangles[i];
			glVertex2f(Vertex->x, Vertex->y);

			Vertex = mesh->Vertecies + mesh->Triangles[i+1];
			glVertex2f(Vertex->x, Vertex->y);

			Vertex = mesh->Vertecies + mesh->Triangles[i+2];
			glVertex2f(Vertex->x, Vertex->y);
		}

		glEnd();
	}
	
}


void Render2Dgo(GameObject & go)
{
	Transformation &transform = go.GetTransformation();
	Transformation &pivot = go.GetPivotTransformation();
	Mesh* mesh = (Mesh*)go.GetMesh();
	Colider* colider = (Colider*)go.GetColider();
	Texture* texture = (Texture*)go.GetTexture();
	MaterialBase * mat = go.GetMaterial();

	if(!go.IsActive())
		return;

/*
	glTranslatef(transform.Position().x, transform.Position().y, 0.0); 
	glTranslatef(pivot.Position().x, pivot.Position().y, 0.0); 
	glRotatef(transform.Rotation().z, 0.0f, 0.0f, 1.0f);
	glTranslatef(-pivot.Position().x, -pivot.Position().y, 0.0); 
*/
	glPushMatrix();

	if(mat!=0)
	{
		mat->Render();
	}
#ifdef RENDER_COLIDERS
	if(colider!=0)	
	{
		glLoadMatrixf((float*)transform.GetModelViewMatrix());
		colider->Render();
	}
#endif

	for(int i=0; i<go.GetChildCount(); ++i)
	{
		glPushMatrix();
		Render2Dgo(*go.GetChild(i));
		glPopMatrix(); 
	}

	glPopMatrix(); 
}

void Renderer::Render2D(GameObject & go)
{
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective( 22.5f, 1, 1, 200);
	glOrtho(0, m_width, -m_height, 0, 1, -1);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
/*
	GLfloat matrix[16];
	glGetFloatv (GL_MODELVIEW_MATRIX, matrix); 
	glm::mat4* test = (glm::mat4*)matrix;
	std::cout<<"glOrtho matrix: " << glm::to_string(*test)<<std::endl;
*/
	glScalef(1.0f, -1.0f, 1.0f);
	glTranslatef(0.0, 0.0, -5.0); 

	Render2Dgo(go);
	

	OGLESYSTEMS::DebugInfo.render();

}

