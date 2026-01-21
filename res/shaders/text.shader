#shader vertex
#version 330 core
layout (location = 0) in vec3 vertex;
layout (location = 1) in vec2 textCoords;
out vec2 TexCoords;

uniform mat4 projection;
uniform mat4 transNumbers;
//uniform mat4 transform;
uniform bool areNumbers = false;

void main()
{
    gl_Position = projection * transNumbers  * vec4(vertex.xy, 0.0, 1.0);
    if(areNumbers){
        // The order is important!!
        gl_Position =  projection * transNumbers * vec4(vertex.xy, 0.0, 1.0);
    }
    TexCoords = textCoords.xy;
}

#shader fragment
#version 330 core
in vec2 TexCoords;
out vec4 color;

uniform sampler2D text;
uniform vec3 textColor;

void main()
{
    float alpha = texture(text, TexCoords).r;
    color = vec4(textColor, alpha);
}
