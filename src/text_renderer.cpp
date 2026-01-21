#include "text_renderer.h"

void TextRenderer::setFontName(){
    std::string projectRootPath = getProjectRoot().string();
    std::string fontsDir = projectRootPath + "/fonts/";
    gaugeFontPath = fontsDir + gaugeFontName;
}

int TextRenderer::loadGaugeFreeTypeLib(){
    // All functions return a value different than 0 whenever an error occurs
    // https://freetype.org/freetype2/docs/tutorial/step1.html

    int libInitRetVal = FT_Init_FreeType(&gaugeFreeTypeLib);
    if (libInitRetVal)
    {
        std::cout << "An error occured during initializing of the gaugeFreeTypeLib" << std::endl;
    }
}

int TextRenderer::loadGaugeFreeTypeFace(){
    int fontFaceRetVal = FT_New_Face(gaugeFreeTypeLib, gaugeFontPath.c_str(), 0, &gaugeFontFace);
    std::cout << "The fontfaceretval: " << fontFaceRetVal << std::endl;
    if (fontFaceRetVal == FT_Err_Unknown_File_Format) {
        std::cout << "The font format is unsupported. Please check font format" << std::endl;
        return -1;
    }
    else if(fontFaceRetVal){
        std::cout << "The font file could not be opened or read, the file could be corrupted" << std::endl;
        std::cout << "Please check the font file" << std::endl;
    }
}

// Definition of Constructors
TextRenderer::TextRenderer(){
    setFontName();
    loadGaugeFreeTypeLib();
    loadGaugeFreeTypeFace();

    // Initializing the Pen Coords as x=0, y=0
    pen.x = 0 * 64;
    pen.y = 0 * 64; 

    // If we do not set the FT_Set_Pixel_Sizes it gives unknow issues for glyph
    FT_Set_Pixel_Sizes(gaugeFontFace, 0, 50);
    slot = gaugeFontFace->glyph;
    prepareQuadLayout();

    // Debuggers
    pointDebugger = new DebugDrawer();

    // Shaders
    textRendererShader = new ShaderProgram(textShaderKey);
    textProjectionLoc  = textRendererShader->getUniformLocation((char*)"projection");
    textTransformLoc   = textRendererShader->getUniformLocation((char*)"transNumbers");
    textColorLoc       = textRendererShader->getUniformLocation((char*)"textColor");
};

int TextRenderer::prepareQuadLayout(){
    /* TEXTURE COORDS
    Texture coords generally follows [0,1] range.
                  0,1         1,1                 
                  TL*         *TR
                    |‾‾‾‾‾‾‾‾‾|
                    |         |
                    |         |
                    |         |
                    |         |
                    |         |
                    |         |
                    |         |
                    |         |
                    |         |  
                    |         |
                    |_________|
                  BL*         *BR
                 0,0           1,0 
                
    Texture Coords
    Bottom Right: 1,0
    Bottom Left : 0,0
    Top Right   : 1,1
    Top Left    : 0,1
    */
    
    // ################ Reference Quad Points ################
    glm::vec3 bottomRight { 100.0f, 100.0f, 0.0f};
    glm::vec3 bottomLeft  {   0.0f, 100.0f, 0.0f};
    glm::vec3 topRight    { 100.0f, 200.0f, 0.0f};
    glm::vec3 topLeft     {   0.0f, 200.0f, 0.0f};
    
    // ################ Texture Coords ################
    glm::vec2 bottomRightTextCoord { 1.0f,  0.0f};
    glm::vec2 bottomLeftTextCoord  { 0.0f,  0.0f};
    glm::vec2 topRightTextCoord    { 1.0f,  1.0f};        
    glm::vec2 topLeftTextCoord     { 0.0f,  1.0f};

    // Creating text Quad Layout with Two Triangle
    float quadVertices[] = {
        // First Triangle
        bottomRight.x, bottomRight.y, bottomRight.z, bottomRightTextCoord.x, bottomRightTextCoord.y,
        topRight.x,    topRight.y,    topRight.z,    topRightTextCoord.x,    topRightTextCoord.y,
        topLeft.x,     topLeft.y,     topLeft.z,     topLeftTextCoord.x,     topLeftTextCoord.y,

        // Second Triangle
        bottomRight.x, bottomRight.y, bottomRight.z, bottomRightTextCoord.x, bottomRightTextCoord.y,
        bottomLeft.x,  bottomLeft.y,  bottomLeft.z,  bottomLeftTextCoord.x,  bottomLeftTextCoord.y,
        topLeft.x,     topLeft.y,     topLeft.z,     topLeftTextCoord.x,     topLeftTextCoord.y,
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

int TextRenderer::renderText(float penX,
                             float penY,
                             std::string text,
                             glm::mat4 projection,
                             glm::mat4 transform,
                             glm::vec3 color,
                             float xOffset,
                             float yOffset){

    // to-do: Add a logic to handle the text location
    pen.x = penX * 64;
    pen.y = penY * 64;

    float limit = 280.0f;
    FT_Pos halfPointX = 0.0f;
    FT_Pos halfPointY = 0.0f;

    FT_Vector calculatorPen {0, 0};
    long int maxRows = 0;
    for (int i=0; i<text.size(); i++) {
        FT_Set_Transform(gaugeFontFace, NULL, &calculatorPen);
        FT_Load_Char(gaugeFontFace, text[i], FT_LOAD_RENDER);
        calculatorPen.x += slot->advance.x;
        calculatorPen.y += slot->advance.y;
        if (slot->bitmap.rows > maxRows)
            maxRows = slot->bitmap.rows;
    }

    double angleRad = std::atan2(penY, penX);
    double polarity = (std::sin(angleRad) >= 0.0) ? 1.0 : -1.0;
    halfPointX = calculatorPen.x / 2.0f;
    halfPointY = (maxRows / 2) * 64.0f;

    //std::cout << "calculatorPen X: " << calculatorPen.x / 64 << std::endl;
    //std::cout << "calculatorPen Y: " << maxRows / 2 << std::endl;

    //std::cout << "Half Point X: " << halfPointX / 64 << std::endl;
    //std::cout << "Half Point Y: " << halfPointY / 64 << std::endl;

    // Adjustment for the numbers and lines 
    pen.x -= halfPointX;
    pen.y -= halfPointY;

    pen.x -= (xOffset * 64.0f);
    pen.y += yOffset * 64.0f * polarity;
    
    /*
    float topRightPointX = penX + (calculatorPen.x / 64) - (halfPointX / 64);
    float topRightPointY = penY + (slot->metrics.horiBearingY / 64) - (maxRows / 2);
    double length = std::sqrt(topRightPointX * topRightPointX + topRightPointY * topRightPointY);
    float xDiff = 0.0f;
    float yDiff = 0.0f;
    if (length > limit){
        std::cout << "Length from origin: " << length << std::endl;
        float diffrence = length - limit;
        double angleRad = std::atan2(topRightPointY, topRightPointX);
        xDiff = diffrence * cos(angleRad);
        yDiff = diffrence * sin(angleRad);

        pointDebugger->drawDebugPoint(std::vector<float>{topRightPointX, topRightPointY}, 0, projection, transform);
        pointDebugger->drawDebugPoint(std::vector<float>{topRightPointX - xDiff, topRightPointY - yDiff}, 0, projection, transform);        

        pen.x -= xDiff / 2 * 64.0f;
        pen.y -= yDiff / 2 * 64.0f;
    }
    */

    /* 
    ##################  Debugging Prints ##################
    std::cout << "---------------------" << std::endl;
    std::cout << "DEBUG Limit: " << limit << std::endl;
    std::cout << "DEBUG Top Right X: " << calculatorPen.x / 64 << std::endl;
    std::cout << "DEBUG Top Right Y: " << maxRows << std::endl;


    std::cout << "DEBUG penX: " << penX << std::endl;
    std::cout << "DEBUG penY: " << penY << std::endl;

    std::cout << "DEBUG pen.x: " << pen.x / 64 << std::endl;
    std::cout << "DEBUG pen.y: " << pen.y / 64 << std::endl;
    std::cout << "---------------------" << std::endl;
    std::cout << "                     " << std::endl;
    */

    //pointDebugger->drawDebugPoint(std::vector<float>{pen.x / 64.0f, pen.y / 64.0f}, 0, projection, transform);

    for (int i=0; i<text.size(); i++) {

        textRendererShader->useShader();
        textRendererShader->setUniformMatrix4fv(textProjectionLoc, projection);
        textRendererShader->setUniformMatrix4fv(textTransformLoc, transform);
        textRendererShader->setUniform3f(textColorLoc, color);

        // I do not need a transform for now --> Set as NULL (Sec param)
        FT_Set_Transform(gaugeFontFace, NULL, &pen);
        FT_Error error = FT_Load_Char(gaugeFontFace, text[i], FT_LOAD_RENDER);
        if (error) {
            // handle error
            std::cout << "The error message: " << error << std::endl;
        }

        int boundingBoxXmax = slot->bitmap_left + slot->bitmap.width;
        int boundingBoxXmin = slot->bitmap_left;
        int boundingBoxYmax = slot->bitmap_top;
        int boundingBoxYmin = slot->bitmap_top - slot->bitmap.rows;

        /*
        std::cout << "###################################################" << std::endl;
        std::cout << "DEBUG slot->bitmap_left: "         << slot->bitmap_left << std::endl;
        std::cout << "DEBUG slot->bitmap_top: "          << slot->bitmap_top << std::endl;
        std::cout << "DEBUG slot->slot->metrics.width: " << slot->metrics.width / 64 << std::endl;
        std::cout << "DEBUG slot->slot->bitmap.width: "  << slot->bitmap.width << std::endl;
        std::cout << "DEBUG slot->slot->bitmap.rows: "   << slot->bitmap.rows << std::endl;
        std::cout << "DEBUG slot->sum: "                 << slot->metrics.width / 64 + slot->metrics.horiBearingX / 64 << std::endl;
        std::cout << "                                                   " << std::endl;
        std::cout << "DEBUG boundingBoxXmax: "           << boundingBoxXmax << std::endl;
        std::cout << "DEBUG boundingBoxXmin: "           << boundingBoxXmin / 64 << std::endl; 
        std::cout << "                                                   " << std::endl;
        std::cout << "DEBUG boundingBoxYmax: " << boundingBoxYmax / 64 << std::endl;
        std::cout << "DEBUG boundingBoxYmin: " << boundingBoxYmin << std::endl;
        std::cout << "###################################################" << std::endl;
        */

        glm::vec3 bottomRight { boundingBoxXmax, boundingBoxYmin, 0.0f};
        glm::vec3 bottomLeft  { boundingBoxXmin, boundingBoxYmin, 0.0f};
        glm::vec3 topRight    { boundingBoxXmax, boundingBoxYmax, 0.0f};
        glm::vec3 topLeft     { boundingBoxXmin, boundingBoxYmax, 0.0f};

        // Note: Normally the OpenGL Texture for drawing things
        /*
        glm::vec2 bottomRightTextCoord { 1.0f,  0.0f};
        glm::vec2 bottomLeftTextCoord  { 0.0f,  0.0f};
        glm::vec2 topRightTextCoord    { 1.0f,  1.0f};        
        glm::vec2 topLeftTextCoord     { 0.0f,  1.0f};
        */
        // But the FreeType has a different alligment!
        // Therefore I have changed texture coords will be the upside down to align my code
        // topRight --> bottomRight
        // topLeft  --> bottomLeft
        glm::vec2 topRightTextCoord    { 1.0f,  0.0f};  
        glm::vec2 topLeftTextCoord     { 0.0f,  0.0f};
        glm::vec2 bottomRightTextCoord { 1.0f,  1.0f};        
        glm::vec2 bottomLeftTextCoord  { 0.0f,  1.0f};

        float quadVertices[] = {
        // First Triangle
        bottomRight.x, bottomRight.y, bottomRight.z, bottomRightTextCoord.x, bottomRightTextCoord.y,
        topRight.x,    topRight.y,    topRight.z,    topRightTextCoord.x,    topRightTextCoord.y,
        topLeft.x,     topLeft.y,     topLeft.z,     topLeftTextCoord.x,     topLeftTextCoord.y,

        // Second Triangle
        bottomRight.x, bottomRight.y, bottomRight.z, bottomRightTextCoord.x, bottomRightTextCoord.y,
        bottomLeft.x,  bottomLeft.y,  bottomLeft.z,  bottomLeftTextCoord.x,  bottomLeftTextCoord.y,
        topLeft.x,     topLeft.y,     topLeft.z,     topLeftTextCoord.x,     topLeftTextCoord.y,
        };

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(quadVertices), quadVertices);

        GLuint Texture;
        glGenTextures(1, &Texture);
        glBindTexture(GL_TEXTURE_2D, Texture);

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RED,
            gaugeFontFace->glyph->bitmap.width,
            gaugeFontFace->glyph->bitmap.rows,
            0,
            GL_RED,
            GL_UNSIGNED_BYTE,
            gaugeFontFace->glyph->bitmap.buffer
        );
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // Point çizdir!!!
        //pointDebugger->drawDebugPoint(std::vector<float>{penX, penY}, 0, projection, transform);

        std::vector<float> xyCoords = {100.0f, 100.0f};

        pen.x += slot->advance.x;
        pen.y += slot->advance.y;
    }
    return 0;
}