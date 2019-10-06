#include "TextMaterialV2.hpp"
#include "OgleSystems.hpp"

//FreeType Headers
#include <ft2build.h>
#include <freetype.h>
#include <ftglyph.h>
#include <ftoutln.h>
#include <fttrigon.h>

#include <stdarg.h> 




void TextV2::setFont(const char * path, int size)
{
	our_font = OGLESYSTEMS::resourceManagerSystem.ObtainFontData(path, size);

    style = new FontStyle( (OGLESYSTEMS::getPathToAssetFolder() + "/assets/Fonts/Lato-Regular.ttf").c_str() , 20);
}
void TextV2::setText_ThSafe(const char * fmt, ...)
{
	m_shaderProgram = OGLESYSTEMS::resourceManagerSystem.ObtainShader("text");


    m_shaderProgram->UseShaderProgram();

	
    // FreeType
    FT_Library ft;
    // All functions return a value different than 0 whenever an error occurred
    if (FT_Init_FreeType(&ft))
        std::cout << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;

    // Load font as face
    FT_Face face;
    if (FT_New_Face(ft, (OGLESYSTEMS::getPathToAssetFolder() + "/assets/Fonts/Lato-Regular.ttf").c_str(), 0, &face))
        std::cout << "ERROR::FREETYPE: Failed to load font" << std::endl;

    // Set size to load glyphs as
    FT_Set_Pixel_Sizes(face, 0, 20);

    // Disable byte-alignment restriction
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1); 

    // Load first 128 characters of ASCII set
    for (GLubyte c = 0; c < 128; c++)
    {
        // Load character glyph 
        if (FT_Load_Char(face, c, FT_LOAD_RENDER))
        {
            std::cout << "ERROR::FREETYTPE: Failed to load Glyph" << std::endl;
            continue;
        }
        // Generate texture
        GLuint texture;
        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RED,
            face->glyph->bitmap.width,
            face->glyph->bitmap.rows,
            0,
            GL_RED,
            GL_UNSIGNED_BYTE,
            face->glyph->bitmap.buffer
        );
        // Set texture options
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);



        tex = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<Texture, 1>(m_shaderProgram->GetProgramID(), "tex");
        blend = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 1>(m_shaderProgram->GetProgramID(), "blendValue" );
        OffsetX = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 1>(m_shaderProgram->GetProgramID(), "OffsetX" );
        og_ModelViewMatrix = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 16>(m_shaderProgram->GetProgramID(), "og_ModelViewMatrix" );
        og_ProjectionMatrix = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 16>(m_shaderProgram->GetProgramID(), "og_ProjectionMatrix" );


        float height = face->glyph->bitmap.rows;
        float width = face->glyph->bitmap.width;

        float y = -face->glyph->bitmap_top;



        float vertices[] = {
             0.0f,  y, 0.0f, 0.0f, 0.0f,
             width, y, 0.0f, 1.0f, 0.0f,
             width, height+y, 0.0f, 1.0f, 1.0f,
             0.0f, height+y, 0.0f, 0.0f, 1.0f
        };



        GLuint VAO, VBO;
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO); 
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);



        glVertexAttribPointer(POSITION_UNIFORM_LOCATION, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(POSITION_UNIFORM_LOCATION);

        //auto texCoord0Loc = glGetAttribLocation(m_shaderProgram->GetProgramID(), "InTexCoord0");
        glVertexAttribPointer(TEXCOORD0_UNIFORM_LOCATION, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(TEXCOORD0_UNIFORM_LOCATION);

        glBindBuffer(GL_ARRAY_BUFFER, 0); 
        glBindVertexArray(0); 


        // Now store character for later use
        Character character = {
            texture,
            glm::ivec2(face->glyph->bitmap.width, face->glyph->bitmap.rows),
            glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top),
            face->glyph->advance.x >> 6,
            VAO, VBO
        };
        Characters.insert(std::pair<GLchar, Character>(c, character));
    }
    // Destroy FreeType once we're finished
    FT_Done_Face(face);
    FT_Done_FreeType(ft);

}


void TextV2::OnAwake()
{

	cachedOffset = offset;

	//LOG_DEBUG("TEXT_MATERIAL OnAwake: %f %s", textWidthPx, go->getName().c_str());
}


void TextV2::RenderText(GLuint shaderId, std::string text, GLfloat x, GLfloat y, GLfloat scale, glm::vec3 color)
{
    // Activate corresponding render state	
    glUniform3f(glGetUniformLocation(shaderId, "textColor"), color.x, color.y, color.z);
    glActiveTexture(GL_TEXTURE0);


    glLoadMatrixf((float*)modelView_matrix);

    auto mvLoc = glGetUniformLocation(m_shaderProgram->GetProgramID(),"og_ModelViewMatrix");
    auto pLoc = glGetUniformLocation(m_shaderProgram->GetProgramID(),"og_ProjectionMatrix");

    m_shaderProgram->UseShaderProgram();
    og_ModelViewMatrix->SetUniform((float*)modelView_matrix);
    float projetion[16];
    glGetFloatv(GL_PROJECTION_MATRIX, projetion);
    og_ProjectionMatrix->SetUniform((float*)projetion);
    
    float offsetX = 0.0f;

    // Iterate through all characters
    std::string::const_iterator c;
    for (c = text.begin(); c != text.end(); c++) 
    {
        Character ch = style->Characters[*c];

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        

        //blend->SetUniform(f_blendValue);
        OffsetX->SetUniform(offsetX);
        offsetX += (ch.Advance);

        glBindTexture(GL_TEXTURE_2D, ch.TextureID);
        glUniform1i(tex->GetLocation(), 0);
        
        glBindVertexArray(ch.VAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

        glDisable(GL_BLEND);



/*
        GLfloat xpos = 0.0f;//x + ch.Bearing.x * scale;
        GLfloat ypos = 0.0f;//y - (ch.Size.y - ch.Bearing.y) * scale;

        GLfloat w = ch.Size.x * scale;
        GLfloat h = ch.Size.y * scale;
        // Update VBO for each character
        GLfloat vertices[6][4] = {
            { xpos,     ypos + h,   0.0, 0.0 },            
            { xpos,     ypos,       0.0, 1.0 },
            { xpos + w, ypos,       1.0, 1.0 },

            { xpos,     ypos + h,   0.0, 0.0 },
            { xpos + w, ypos,       1.0, 1.0 },
            { xpos + w, ypos + h,   1.0, 0.0 }           
        };
        // Render glyph texture over quad
        glBindTexture(GL_TEXTURE_2D, ch.TextureID);
        // Update content of VBO memory
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices); // Be sure to use glBufferSubData and not glBufferData

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        // Render quad
        glDrawArrays(GL_TRIANGLES, 0, 6);
        // Now advance cursors for next glyph (note that advance is number of 1/64 pixels)
        x += (ch.Advance >> 6) * scale; // Bitshift by 6 to get value in pixels (2^6 = 64 (divide amount of 1/64th pixels by 64 to get amount of pixels))
        */
    }
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void TextV2::Render()
{
    glLoadMatrixf((float*)modelView_matrix);
	m_shaderProgram->UseShaderProgram();
    
    RenderText(m_shaderProgram->GetProgramID(), "Tyra", 0.0f, 0.0f, 1.0f, glm::vec3(0.5, 0.8f, 0.2f));
    //RenderText(m_shader->GetProgramID(), "(C) LearnOpenGL.com", 540.0f, 570.0f, 0.5f, glm::vec3(0.3, 0.7f, 0.9f));
};


void TextV2::SetBlendValue(float blend)
{
	f_blendValue = blend;
}
