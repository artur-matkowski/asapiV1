#include "ShadedMaterial.hpp"
#include "OgleSystems.hpp"


ShadedMaterial::ShadedMaterial(const string& shadername, const Vector2f& dims, const vector<UniformBase*>& _uniforms)
{
	m_shaderProgram = OGLESYSTEMS::resourceManagerSystem.ObtainShader(shadername);

	uniormCount = _uniforms.size();

	uniforms = new UniformBase*[uniormCount];

	for(int i=0; i<uniormCount; ++i)
	{
		uniformMap.emplace(_uniforms[i]->GetName(), _uniforms[i]);
		uniforms[i] = _uniforms[i];
	}

	height = dims.y;
	width = dims.x;
}


void ShadedMaterial::SetTextures(const vector<string>& imageNames, const vector<string>& uniformNames)
{
	if(textures!=0)
		delete textures;

	texturesCount = imageNames.size();
	textures = new UniformTexture*[texturesCount];
	textureMap.clear();
	
	for(int i=0; i<texturesCount; ++i)
	{
		textures[i] = new UniformTexture(uniformNames[i]);
		(*textures[i]).SetUniform( OGLESYSTEMS::resourceManagerSystem.ObtainTexture(imageNames[i]) );
		textureMap[uniformNames[i]] = textures[i];
	}
}

ShadedMaterial::~ShadedMaterial()
{
	for(int i=0; i<uniformMap.size(); ++i)
	{
		delete uniforms[i];
	}
	if(uniforms!=0)
		delete uniforms;

	for(int i=0; i<textureMap.size(); ++i)
	{
		delete textures[i];
	}
	if(textures!=0)
		delete textures;
}

UniformBase* ShadedMaterial::GetUniform(const string& name)
{
	return uniformMap[name];
}

UniformTexture* ShadedMaterial::GetTextureUniform(const string& name)
{
	return textureMap[name];
}


void ShadedMaterial::Render()
{

	glPushMatrix();
	glLoadMatrixf((float*)modelView_matrix);

	uint shaderProgramID;

	m_shaderProgram->UseShaderProgram();
	shaderProgramID = m_shaderProgram->GetProgramID();

	for(int i=0; i<uniormCount; ++i)
	{
		uniforms[i]->glUniform(shaderProgramID);
	}
	for(int i=0; i<texturesCount; ++i)
	{
		textures[i]->glUniform(shaderProgramID, i);
	}

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	//glColor3f(m_opacity * m_maskColor.x, m_opacity * m_maskColor.y, m_opacity * m_maskColor.z);
	//glColor4f(m_maskColor.x, m_maskColor.y, m_maskColor.z, m_opacity);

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
