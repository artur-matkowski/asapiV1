#include "FlameMaterial.hpp"
#include <vector>
#include <fstream>
#include <sstream>
#include "OpenGL.hpp"
#include "OgleSystems.hpp"
#include "glm/gtx/string_cast.hpp"
#include <iostream>


FlameMaterial::FlameMaterial()
{
	m_shaderProgram = OGLESYSTEMS::resourceManagerSystem.ObtainShader("flame");

	resolution[0] = 80.0;
	resolution[1] = 150.0;
}
FlameMaterial::~FlameMaterial()
{

}


void FlameMaterial::Render()
{
	glPushMatrix();

	GLfloat matrix[16];
	glGetFloatv (GL_MODELVIEW_MATRIX, matrix); 
	glm::mat4* test = (glm::mat4*)matrix;
	std::cout<<"original matrix: " << glm::to_string(*test)<<std::endl;
	
	glLoadIdentity();
	glm::mat4 Projection = glm::perspective(glm::radians(22.5f), (float) 1024 / (float)600, 0.1f, 100.0f);
	glm::mat4 Ortho = glm::ortho(0, 1024, -600, 0, 1, -1);
	//std::cout<<"my Ortho matrix: " << glm::to_string(Ortho)<<std::endl;

	glm::mat4 View = glm::lookAt(
	    glm::vec3(0.0f ,0.0f ,-5.0f ), // Camera is at (4,3,3), in World Space
	    glm::vec3(0.0f ,0.0f ,0.0f), // and looks at the origin
	    glm::vec3(0.0f ,-1.0f ,0.0f)  // Head is up (set to 0,-1,0 to look upside-down)
	    );
	glm::mat4 MV = *go->GetTransformation().GetMatrix() * glm::scale( View, glm::vec3(1.0f ,1.0f ,1.0f)) ;

	//glm::mat4 unit = glm::scale( glm::mat4(1.0f), glm::vec3(1.0f ,-1.0f ,1.0f)) ;
	//std::cout<<"unit matrix: " << glm::to_string(unit)<<std::endl<<std::endl;

	glLoadMatrixf((float*)&MV);
	//glScalef(1.0f, -1.0f, 1.0f);

	glGetFloatv (GL_MODELVIEW_MATRIX, matrix); 
	test = (glm::mat4*)matrix;
	std::cout<<"new matrix: " << glm::to_string(MV)<<std::endl<<std::endl;
	
	float width = resolution[0];
	float height = resolution[1];

	m_shaderProgram->UseShaderProgram();

	glUniform1f(glGetUniformLocation(m_shaderProgram->GetProgramID(), "time"), this->time);
	glUniform2fv(glGetUniformLocation(m_shaderProgram->GetProgramID(), "resolution"), 1, this->resolution);


	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glColor3f(m_opacity * m_maskColor.x, m_opacity * m_maskColor.y, m_opacity * m_maskColor.z);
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
	glPopMatrix(); 
}


void FlameMaterial::Update(float deltaTime)
{
	time += deltaTime;
}

