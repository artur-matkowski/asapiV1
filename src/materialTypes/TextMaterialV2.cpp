#include "TextMaterialV2.hpp"
#include "OgleSystems.hpp"

//FreeType Headers
#include <ft2build.h>
#include <freetype.h>
#include <ftglyph.h>
#include <ftoutln.h>
#include <fttrigon.h>

#include <stdarg.h> 




void Text::setFont(const char * path, int size)
{
    fontSize = (float)size;

    style = OGLESYSTEMS::resourceManagerSystem.ObtainFontStyle(path, size);


    m_shaderProgram = OGLESYSTEMS::resourceManagerSystem.ObtainShader("text");

    m_shaderProgram->UseShaderProgram();

    tex = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<Texture, 1>(m_shaderProgram->GetProgramID(), "tex", "text");
    OffsetX = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 1>(m_shaderProgram->GetProgramID(), "OffsetX", "text");
    OffsetY = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 1>(m_shaderProgram->GetProgramID(), "OffsetY", "text");
    textColor = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<Vector3f, 1>(m_shaderProgram->GetProgramID(), "textColor", "text");
    og_ModelViewMatrix = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 16>(m_shaderProgram->GetProgramID(), "og_ModelViewMatrix", "text");
    og_ProjectionMatrix = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 16>(m_shaderProgram->GetProgramID(), "og_ProjectionMatrix", "text");


    color = glm::vec3(1.0f, 1.0f, 1.0f);

}
void Text::setText_ThSafe(const char * fmt, ...)
{
    mut.lock();
    bzero(text, 256);

    va_list     ap;                                     // Pointer To List Of Arguments

    va_start(ap, fmt);                                  // Parses The String For Variables
    vsprintf(text, fmt, ap);                        // And Converts Symbols To Actual Numbers
    va_end(ap);                                         // Results Are Stored In Text


    if(characters!=0)
        delete characters;

    charactersCount = strlen(text);

    characters = new Character*[charactersCount];

    for (int i = 0; i < charactersCount; ++i)
    {
        characters[i] = &(style->Characters[text[i]]);
    }

    mut.unlock();


}


void Text::OnAwake()
{

	//LOG_DEBUG("TEXT_MATERIAL OnAwake: %f %s", textWidthPx, go->getName().c_str());
}



void Text::Render()
{
    glLoadMatrixf((float*)modelView_matrix);
	m_shaderProgram->UseShaderProgram();


    textColor->SetUniform(color);
    glActiveTexture(GL_TEXTURE0);

    glLoadMatrixf((float*)modelView_matrix);

    auto mvLoc = glGetUniformLocation(m_shaderProgram->GetProgramID(),"og_ModelViewMatrix");
    auto pLoc = glGetUniformLocation(m_shaderProgram->GetProgramID(),"og_ProjectionMatrix");

    og_ModelViewMatrix->SetUniform((float*)modelView_matrix);
    float projetion[16];
    glGetFloatv(GL_PROJECTION_MATRIX, projetion);
    og_ProjectionMatrix->SetUniform((float*)projetion);
    
    float offsetX = 0.0f;
    float offsetY = 0.0f;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);



    for (int i = 0; i < charactersCount; ++i)
    {
        mut.lock();
        Character *ch = characters[i];
        mut.unlock();

        if(ch->actualCharacter == '\n')
        {
            offsetX = 0.0f;
            offsetY += fontSize;
            continue;
        }



        glActiveTexture(GL_TEXTURE0);

        glBindTexture(GL_TEXTURE_2D, ch->TextureID); 
        /*       
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
        */
        glUniform1i(tex->GetLocation(), 0);

        TEXTURESWITCH();



        //blend->SetUniform(f_blendValue);
        OffsetX->SetUniform(offsetX);
        OffsetY->SetUniform(offsetY);
        offsetX += (ch->Advance);

        
        glBindVertexArray(ch->VAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

    }
    
    glDisable(GL_BLEND);
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
};


void Text::SetBlendValue(float blend)
{
	f_blendValue = blend;
}
