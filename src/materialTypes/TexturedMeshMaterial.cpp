#include "TexturedMeshMaterial.hpp"
#include "GameObject.hpp"
#include "OgleSystems.hpp"

/*
TexturedMeshMaterial::TexturedMeshMaterial(const char * assetPath, Mesh* _mesh)
{
	tex = OGLESYSTEMS::resourceManagerSystem.ObtainTexture(assetPath);
	mesh = _mesh;
}

TexturedMeshMaterial::~TexturedMeshMaterial()
{
	delete mesh;
}

void TexturedMeshMaterial::Init(GameObject & _go)
{
	go = &_go;
};

void TexturedMeshMaterial::Render()
{
	glLoadMatrixf((float*)modelView_matrix);
	
	Vector3f *Vertex;
	Vector2f *UVs;

	m_shaderProgram->ResetShaderProgram();

	glEnable(GL_TEXTURE_2D);

	tex->BindTexture();

	glColor3f(m_opacity * m_maskColor.x, m_opacity * m_maskColor.y, m_opacity * m_maskColor.z);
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
*/