#include "FontStyle.hpp"
#include "LOG.hpp"
#include "OgleSystems.hpp"

//FreeType Headers
#include <ft2build.h>
#include <freetype.h>
#include <ftglyph.h>
#include <ftoutln.h>
#include <fttrigon.h>

#include "Uniform.hpp"

FontStyle::FontStyle(const string& path, int size){

    // FreeType
    FT_Library ft;
    // All functions return a value different than 0 whenever an error occurred
    if (FT_Init_FreeType(&ft))
    	LOG_ERROR("ERROR::FREETYPE: Could not init FreeType Library", 0);

    // Load font as face
    FT_Face face;
    //if (FT_New_Face(ft, (OGLESYSTEMS::getPathToAssetFolder() + "/assets/Fonts/Lato-Regular.ttf").c_str(), 0, &face))
    if (FT_New_Face(ft, path.c_str(), 0, &face))
        LOG_ERROR("ERROR::FREETYPE: Failed to load font", 0);

    // Set size to load glyphs as
    FT_Set_Pixel_Sizes(face, 0, size);

    // Disable byte-alignment restriction
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1); 

    // Load first 128 characters of ASCII set
    for (GLubyte c = 0; c < 128; c++)
    {
        // Load character glyph 
        if (FT_Load_Char(face, c, FT_LOAD_RENDER))
        {
            LOG_ERROR("ERROR::FREETYTPE: Failed to load Glyph", 0);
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

/*

        tex = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<Texture, 1>(m_shaderProgram->GetProgramID(), "tex");
        blend = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 1>(m_shaderProgram->GetProgramID(), "blendValue" );
        OffsetX = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 1>(m_shaderProgram->GetProgramID(), "OffsetX" );
        og_ModelViewMatrix = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 16>(m_shaderProgram->GetProgramID(), "og_ModelViewMatrix" );
        og_ProjectionMatrix = OGLESYSTEMS::resourceManagerSystem.ObtainUniformData<float, 16>(m_shaderProgram->GetProgramID(), "og_ProjectionMatrix" );

*/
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

Character* FontStyle::ObtainCharacterData(GLchar c)
{
	return &Characters[c];
}