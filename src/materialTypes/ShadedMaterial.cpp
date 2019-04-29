#include "ShadedMaterial.hpp"
#include "OgleSystems.hpp"


ShadedMaterial::ShadedMaterial(const string& shadername, const vector<UniformBase*>& _uniforms)
{
	m_shaderProgram = OGLESYSTEMS::resourceManagerSystem.ObtainShader(shadername);

	uniormCount = _uniforms.size();

	uniforms = new UniformBase*[uniormCount];

	for(int i=0; i<uniormCount; ++i)
	{
		uniformMap.emplace(_uniforms[i]->GetName(), _uniforms[i]);
		uniforms[i] = _uniforms[i];
	}
}

ShadedMaterial::~ShadedMaterial()
{
	for(int i=0; i<uniformMap.size(); ++i)
	{
		delete uniforms[i];
	}
}

UniformBase* ShadedMaterial::GetUniform(const string& name)
{
	return uniformMap[name];
}


void ShadedMaterial::Render()
{
	float height = 30;
	float width = 90;
	uint shaderProgramID;

	Vector3f s = {1.0f, 1.0f, 0.0f};

	m_shaderProgram->UseShaderProgram();
	shaderProgramID = m_shaderProgram->GetProgramID();

	for(int i=0; i<uniormCount; ++i)
	{
		uniforms[i]->glUniform(shaderProgramID);
	}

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
}
