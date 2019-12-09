#include "TexturedStreamedMaterial.hpp"
#include "OgleSystems.hpp"

TexturedStreamedMaterial::TexturedStreamedMaterial(const int& port)
	//:MaterialBase( )
{
	m_shaderProgram =  OGLESYSTEMS::resourceManagerSystem.ObtainShader("Textured2");
	m_shaderProgram->UseShaderProgram();

	texture = OGLESYSTEMS::resourceManagerSystem.ObtainTexture(port);

	tex = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<Texture, 1>(m_shaderProgram->GetProgramID(), "texA", "Textured2");
	tex->SetUniform( texture, 0);
	blend = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 1>(m_shaderProgram->GetProgramID(), "blendValue", "Textured2");

	height = (float)tex->GetTexture()->GetHeight();
	width = (float)tex->GetTexture()->GetWidth();


	float vertices[] = {
	     0.0f,  0.0f, 0.0f, 0.0f, 1.0f,
	     width, 0.0f, 0.0f, 1.0f, 1.0f,
	     width, height, 0.0f, 1.0f, 0.0f,
	     0.0f, height, 0.0f, 0.0f, 0.0f
	};


    glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO); 
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

 	auto texCoord0Loc = glGetAttribLocation(m_shaderProgram->GetProgramID(), "InTexCoord0");
    glVertexAttribPointer(texCoord0Loc, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(texCoord0Loc);

	glBindBuffer(GL_ARRAY_BUFFER, 0); 
	glBindVertexArray(0); 
}
TexturedStreamedMaterial::~TexturedStreamedMaterial()
{
}

void TexturedStreamedMaterial::SetBlendValue(const float& blendValue)
{
	f_blendValue = blendValue;
}

void TexturedStreamedMaterial::Render()
{
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	
	glLoadMatrixf((float*)modelView_matrix);

	m_shaderProgram->UseShaderProgram();

	blend->SetUniform(f_blendValue);
	tex->SetUniform( texture, 0);
	
	glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

	glDisable(GL_BLEND);

	glBindTexture(GL_TEXTURE_2D, 0);
}


void TexturedStreamedMaterial::SetHeight(float _height)
{
	height = _height;
}
void TexturedStreamedMaterial::SetWidth(float _width)
{
	width = _width;
}

float TexturedStreamedMaterial::GetHeight()
{
	return height;
}
float TexturedStreamedMaterial::GetWidth()
{
	return width;
}


float& TexturedStreamedMaterial::GetBlendValueReference()
{
	return f_blendValue;
}