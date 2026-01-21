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
  gl_Position = projection * vec4(position, 1.0f);
  //Added for debugging purposes
  //Related to drawPoint() function!
  //gl_PointSize = 120.0f; // Size in pixels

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
uniform bool isInsideOut = false;
vec4 col = vec4(0.95, 0.95, 0.95, 1.0f);
uniform vec4 outColor;
void main()
{
  vec2 xy = TexCoords.xy;
  float opacity;
  
  if(isGlowCircle == true){
    if(xy.x >= 0.1){
      opacity = smoothstep(0.0, 0.4, xy.x);
      col = vec4(0.95, 0.95, 0.95, opacity);
      col = vec4(0.95, 0.95, 0.95, gl_FragCoord.x * 0.01);
    }
    else if(xy.x >= 0.2){
      col = vec4(0.95, 0.95, 0.95, 0.6);
    }
    else{
      col = vec4(0.95, 0.95, 0.95, 0.0);
    }
    col = vec4(0.95, 0.95, 0.95, xy.x * 0.1);
    if(isGlowWhite == true)
      col = vec4(0.9, 0.95, 0.95, xy.y * 0.2);
    else
      col = vec4(0.95, 0.03, 0.03, xy.y * 0.25);
  }
  else if (outColor != vec4(0.0)) {
    col = outColor;
  }
  else{
    col = vec4(1.0f, 1.0f, 1.0f, 1.0f);
  }

  if(isInsideOut) {
      float d = abs(xy.y - 0.5);
      float alpha = exp(-d * d * 10.0) * 0.6;
      col = vec4(0.25, 0.25, 0.25, alpha);
  }

  //col = vec4(xy.x, xy.y * 0.05, 0.7f, 1.0f);
  color = col;  
  
};


// #shader fragment
// #version 330 core
// in vec2 TexCoords;
// uniform float time;

// void main() {
//   //vec3 col = vec3(cos(time), cos(time), sin(time));
//   vec4 col = vec4(0.95, 0.5 * TexCoords.y, 0.03, 0.6);
//   // Output to screen
// 	gl_FragColor = col;
// }