#include "TexturedMeshMaterial.hpp"
#include "GameObject.hpp"


TexturedMeshMaterial::TexturedMeshMaterial(const char * assetPath, Mesh* _mesh)
{
	tex = new Texture(assetPath);
	mesh = _mesh;
}

TexturedMeshMaterial::~TexturedMeshMaterial()
{
	delete tex;
	delete mesh;
}

void TexturedMeshMaterial::Init(GameObject & _go)
{
	go = &_go;
};

void TexturedMeshMaterial::Render()
{
	Vector3f *Vertex;
	Vector2f *UVs;

	glEnable(GL_TEXTURE_2D);

	tex->GetTexture().BindTexture();

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glColor3f(maskColor.x, maskColor.y, maskColor.z);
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

void TexturedMeshMaterial::SetMaskColor(const Vector3f & color)
{
	maskColor = color;
}