#shader vertex
#version 330 core

layout (location=0) in vec3 position;
layout (location=1) in vec2 textureCoords;

out vec2 TexCoords;
uniform mat4 transform;

uniform bool isRightSide = false;
uniform bool isOuterCircle = false;
uniform mat4 projection;

void main()
{

  TexCoords = vec2(textureCoords.x, textureCoords.y);
  gl_Position = projection * transform * vec4(position, 1.0f);
  if(isOuterCircle){
    gl_Position = projection * transform * vec4(position, 1.0f);

  }
};

#shader fragment
#version 330 core

in vec2 TexCoords;
out vec4 color;
uniform bool isGlowCircle = true;
uniform bool isGlowWhite = true;
vec4 col = vec4(0.95, 0.95, 0.95, 1.0f);

void main()
{
  //vec2 xy = TexCoords.xy;
  vec2 textCoords = TexCoords.xy;
  float opacity;
  col = vec4(1.0f, 1.0f, 1.0f, textCoords.x);
  color = col;  
  
};
