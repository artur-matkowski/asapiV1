#include "ShadedMaterial.hpp"
#include <vector>
#include <fstream>
#include <sstream>
#include "OpenGL.hpp"

ShadedMaterial::ShadedMaterial(const char* assetPath)
{
	m_shaderProgram.LoadShaderProgram("shaders/SimpleVertexShader");
	//shaderID = LoadShaders("shaders/SimpleVertexShader.vert.glsl", "shaders/SimpleFragmentShader.frag.glsl");
}
ShadedMaterial::~ShadedMaterial()
{

}


void ShadedMaterial::Render()
{
	
	float height = 100;
	float width = 100;

	//glUseProgram(shaderID);
	m_shaderProgram.UseShaderProgram();

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glColor3f(maskColor.x, maskColor.y, maskColor.z);
	glBegin(GL_QUADS);

	glNormal3f(0.0, 0.0, 1.0);

	glTexCoord2f(0.0, 1.0);
	glVertex2f(0.0, 0.0);

	glTexCoord2f(1.0, 1.0);
	glVertex2f(width, 0.0);

	glTexCoord2f(1.0, 0.0);
	glVertex2f(width, height);

	glTexCoord2f(0.0, 0.0);
	glVertex2f(0.0, height);


	glEnd();

	glDisable(GL_BLEND);
	glUseProgram(0);
}

void ShadedMaterial::SetMaskColor(const Vector3f & color)
{
	maskColor = color;
}
