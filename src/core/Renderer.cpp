#include "Renderer.hpp"
#include "Text.hpp"

Renderer::Renderer(float width, float height)
	:m_height(height)
	,m_width(width)
{

}

void glRenderTriangles3D(Mesh* mesh, Vector3f color)
{
	Vector3f *Vertex, *Normal;
	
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

		//printf("jestem tu %d\n", mesh->TrianglesCount);
		glTranslatef(transform.Position().x, transform.Position().y, transform.Position().z); 
		glRotatef(transform.Rotation().y, 0.0f, 1.0f, 0.0f);
		glRotatef(transform.Rotation().x, 1.0f, 0.0f, 0.0f);
		glRotatef(transform.Rotation().z, 0.0f, 0.0f, 1.0f);

		glPushMatrix();
		if(mesh!=0 && go.IsVisible())
			glRenderTriangles3D(mesh, go.color);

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

		texture->GetTexture().BindTexture();

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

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

/*
	GLfloat mat[16], xOut[3], xIn[3];
	glGetFloatv(GL_MODELVIEW_MATRIX, mat);


	xIn[0] = transform.Position().x;
	xIn[1] = transform.Position().y;
	xIn[2] = 0.0f;

	xOut[0] = mat[0] * xIn[0] + mat[4] * xIn[1] + mat[8] * xIn[2] + mat[12];
	xOut[1] = mat[1] * xIn[0] + mat[5] * xIn[1] + mat[9] * xIn[2] + mat[13];
	xOut[2] = mat[2] * xIn[0] + mat[6] * xIn[1] + mat[10] * xIn[2] + mat[14];
	float d = mat[3] * xIn[0] + mat[7] * xIn[1] + mat[11] * xIn[2] + mat[15];

	xOut[0] /= d;
	xOut[1] /= d;
	xOut[2] /= d;

	xOut[0] = (1.0+xOut[0]) * 512.0;
	xOut[1] = (1.0-xOut[1]) * 300.0;


	LOG_DEBUG("position after transform %s: fec3f(%.1f,%.1f,%.1f)", go.getPath().c_str() , xOut[0], xOut[1], xOut[2]);
*/

	glTranslatef(transform.Position().x, transform.Position().y, 0.0); 
	glTranslatef(pivot.Position().x, pivot.Position().y, 0.0); 
	glRotatef(transform.Rotation().z, 0.0f, 0.0f, 1.0f);
	glTranslatef(-pivot.Position().x, -pivot.Position().y, 0.0); 

	glPushMatrix();


	

	if(mesh!=0 && go.IsVisible())
		glRenderTriangles2D(mesh, go.color, texture);

	if(colider!=0)	
		colider->Render();

	for(int i=0; i<go.GetChildCount(); ++i)
	{
		glPushMatrix();
		Render2Dgo(*go.GetChild(i));
		glPopMatrix(); 
	}

	ComponentBase* text = go.GetComponent(TEXT);
	if(text != 0)
	{
		((Text*)text)->Render();
	}

	glPopMatrix(); 
}

void Renderer::Render2D(GameObject & go)
{
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective( 22.5f, 1, 1, 200);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	glOrtho(0, m_width, -m_height, 0, 1, -1);

	glScalef(1.0f, -1.0f, 1.0f);
	glTranslatef(0.0, 0.0, -5.0); 

	Render2Dgo(go);
}

