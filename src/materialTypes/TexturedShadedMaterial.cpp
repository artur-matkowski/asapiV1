#include "TexturedShadedMaterial.hpp"
#include "OgleSystems.hpp"

TexturedShadedMaterial::TexturedShadedMaterial(const char* texAPath)
	//:MaterialBase( )
{
	m_shaderProgram =  OGLESYSTEMS::resourceManagerSystem.ObtainShader("Textured2");
	m_shaderProgram->UseShaderProgram();

	texture = OGLESYSTEMS::resourceManagerSystem.ObtainTexture(texAPath);

	tex = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<Texture, 1>(m_shaderProgram->GetProgramID(), "texA");
	tex->SetUniform( texture, 0);
	blend = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 1>(m_shaderProgram->GetProgramID(), "blendValue" );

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
	// texture coord attribute
 	auto texCoord0Loc = glGetAttribLocation(m_shaderProgram->GetProgramID(), "InTexCoord0");
			//LOG_DEBUG("uniform location shader:%d uniform loc:%d", _shaderProgramID, texCoord0Loc);
    glVertexAttribPointer(texCoord0Loc, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    //glTexCoordPointer(2, GL_FLOAT, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(texCoord0Loc);

	glBindBuffer(GL_ARRAY_BUFFER, 0); 
	glBindVertexArray(0); 
}
TexturedShadedMaterial::~TexturedShadedMaterial()
{
}

void TexturedShadedMaterial::SetBlendValue(const float& blendValue)
{
	f_blendValue = blendValue;
}

void TexturedShadedMaterial::Render()
{
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	
	glLoadMatrixf((float*)modelView_matrix);

	m_shaderProgram->UseShaderProgram();

	blend->SetUniform(f_blendValue);
	tex->SetUniform( texture, 0);
/*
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
*/
	glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

	glDisable(GL_BLEND);

	glBindTexture(GL_TEXTURE_2D, 0);
}


void TexturedShadedMaterial::SetHeight(float _height)
{
	height = _height;
}
void TexturedShadedMaterial::SetWidth(float _width)
{
	width = _width;
}

float TexturedShadedMaterial::GetHeight()
{
	return height;
}
float TexturedShadedMaterial::GetWidth()
{
	return width;
}


float& TexturedShadedMaterial::GetBlendValueReference()
{
	return f_blendValue;
}