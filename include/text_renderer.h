#ifndef TEXTRENDERER_H
#define TEXTRENDERER_H

#include <ft2build.h>
#include FT_FREETYPE_H

#include "gl_header_wrapper.h"
#include "utils.h"
// <iostream> and <glm.hpp>, <type_ptr.hpp> imported from "utils.h"
#include "debug_drawer.h"

class TextRenderer {
private:
    FT_Library gaugeFreeTypeLib;
    FT_Face gaugeFontFace;
    std::string gaugeFontName = "northstarsuperital.ttf";
    std::string gaugeFontPath;

    GLuint VAO, VBO;
    FT_GlyphSlot slot;
    FT_Vector pen;

    void setFontName();
    int loadGaugeFreeTypeLib();
    int loadGaugeFreeTypeFace();
    int prepareQuadLayout();

    // Debuggers
    DebugDrawer *pointDebugger;

    // Shaders 
    std::string textShaderKey = "text_shader";
    ShaderProgram *textRendererShader;
    // Text Renderer GLSL Variables
    unsigned int textProjectionLoc;
    unsigned int textTransformLoc;
    unsigned int textColorLoc;

public:
    TextRenderer(); 
    int renderText(float penX,
                   float penY,
                   std::string text,
                   glm::mat4 projection,
                   glm::mat4 tranform,
                   glm::vec3 color,
                   float xOffset,
                   float yOffset);
};
#endif
