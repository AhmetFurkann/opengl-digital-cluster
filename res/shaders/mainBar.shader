#shader vertex
#version 330 core

layout (location=0) in vec3 position;
layout (location=1) in vec2 TextureCoords;

uniform bool isNeedle = false;

uniform mat4 transform;
uniform mat4 projection;
uniform bool isMiddleBars = false;

out vec2 TexCoord;
void main()
{
  TexCoord = vec2(TextureCoords.x, TextureCoords.y);

  gl_Position = projection * transform * vec4(position, 1.0f);
  if(isMiddleBars){
    gl_Position = projection * transform * vec4(position, 1.0f);
  }
  else if(isNeedle){
    gl_Position = projection *  transform * vec4(position, 1.0f);
  }

};

#shader fragment
#version 330 core
in vec2 TexCoord;
out vec4 color;

uniform float barType = 0.0;
uniform bool isTwistedTapered = false;
uniform float maxWidth = 0.275;
uniform float minWidth = 0.1;
uniform bool isNeedleFragment = false;
uniform vec3 outColor;
void main()
{
  vec2 xy = TexCoord.xy;
  vec4 col;
  float m;
  float opacity;

  if(barType == 0.0){

      opacity = smoothstep(1.0, 0.3, xy.x);
      col = vec4(1.0, 1.0, 1.0, opacity);

      //opacity = smoothstep(1.0, 0.6, xy.x);
      //col = vec4(1.0, 1.0, 1.0, opacity);
    if(xy.x >= 0.3 && xy.x <0.5){

        opacity = smoothstep(0.0, 0.35, xy.y);
        col *= vec4(1.0, 1.0, 1.0, opacity);

        opacity = smoothstep(1.0, 0.65, xy.y);
        col *= vec4(1.0, 1.0, 1.0, opacity);
      }

      else if(xy.x >= 0.5){
        opacity = smoothstep(0.0, 0.4, xy.y);
        col *= vec4(1.0, 1.0, 1.0, opacity);

        opacity = smoothstep(1.0, 0.6, xy.y);
        col *= vec4(1.0, 1.0, 1.0, opacity);
      }

      else{
        opacity = smoothstep(0.0, 0.3, xy.y);
        col *= vec4(1.0, 1.0, 1.0, opacity);

        opacity = smoothstep(1.0, 0.7, xy.y);
        col *= vec4(1.0, 1.0, 1.0, opacity);
      }

      //col *= vec4(1.0f, 1.0f, 1.0f, opacity);
      //col *= vec4(1.0f, 1.0f, 1.0f, 0.7f);
      //m = smoothstep(0.0, 0.4, xy.y);
      //m *= smoothstep(1.0, 0.6, xy.y);
      //m *= smoothstep(1.0, 0.3, xy.x);
      //col += m;
      //col *= mix(vec3(1.0, 1.0, 1.0), vec3(0.1f, 0.1f, 0.1f), smoothstep(0.4, 1.0, xy.x));

      col *= vec4(1.0, 1.0, 1.0, 1.0);

  }
  else if(barType == 0.1){
    col = vec4(1.0f, 1.0f, 1.0f, 1.0f);
  }


  else if(barType == 1.0){

      opacity = smoothstep(1.0, 0.3, xy.x);
      col = vec4(1.0, 1.0, 1.0, opacity);

      //opacity = smoothstep(1.0, 0.6, xy.x);
      //col = vec4(1.0, 1.0, 1.0, opacity);
    if(xy.x >= 0.3 && xy.x <0.5){

        opacity = smoothstep(0.0, 0.35, xy.y);
        col *= vec4(1.0, 1.0, 1.0, opacity);

        opacity = smoothstep(1.0, 0.65, xy.y);
        col *= vec4(1.0, 1.0, 1.0, opacity);
      }

      else if(xy.x >= 0.5){
        opacity = smoothstep(0.0, 0.4, xy.y);
        col *= vec4(1.0, 1.0, 1.0, opacity);

        opacity = smoothstep(1.0, 0.6, xy.y);
        col *= vec4(1.0, 1.0, 1.0, opacity);
      }

      else{
        opacity = smoothstep(0.0, 0.3, xy.y);
        col *= vec4(1.0, 1.0, 1.0, opacity);

        opacity = smoothstep(1.0, 0.7, xy.y);
        col *= vec4(1.0, 1.0, 1.0, opacity);
      }

      //col *= vec4(1.0f, 1.0f, 1.0f, opacity);
      //col *= vec4(1.0f, 1.0f, 1.0f, 0.7f);
      //m = smoothstep(0.0, 0.4, xy.y);
      //m *= smoothstep(1.0, 0.6, xy.y);
      //m *= smoothstep(1.0, 0.3, xy.x);
      //col += m;
      //col *= mix(vec3(1.0, 1.0, 1.0), vec3(0.1f, 0.1f, 0.1f), smoothstep(0.4, 1.0, xy.x));

      col *= vec4(1.0, 1.0, 1.0, 0.5);
  }

  else if(barType == 1.1){

      opacity = smoothstep(1.0, 0.3, xy.x);
      col = vec4(0.90, 0.05, 0.05, opacity);

    if(xy.x >= 0.3 && xy.x <0.5){

        opacity = smoothstep(0.0, 0.35, xy.y);
        col *= vec4(0.90, 0.05, 0.05, opacity);

        opacity = smoothstep(1.0, 0.65, xy.y);
        col *= vec4(0.90, 0.05, 0.05, opacity);
      }

      else if(xy.x >= 0.5){
        opacity = smoothstep(0.0, 0.4, xy.y);
        col *= vec4(0.90, 0.05, 0.05, opacity);

        opacity = smoothstep(1.0, 0.6, xy.y);
        col *= vec4(0.90, 0.05, 0.05, opacity);
      }

      else{
        opacity = smoothstep(0.0, 0.3, xy.y);
        col *= vec4(0.90, 0.05, 0.05, opacity);

        opacity = smoothstep(1.0, 0.7, xy.y);
        col *= vec4(0.90, 0.05, 0.05, opacity);
      }
      col *= vec4(0.90, 0.05, 0.05, opacity);
      //col *= vec4(1.0, 1.0, 1.0, 0.8);
  }


  //Small Middle Bar Drawer
  else if(barType == 2.0){
    vec3 defaultColor = vec3(1.0f, 1.0f, 1.0f);
    m = smoothstep(0.0, 0.40, xy.y);
    m *= smoothstep(0.9, 0.60, xy.y);
    m *= smoothstep(0.9, 0.60, xy.x);
    m *= smoothstep(0.0, 0.40, xy.x);

    if (outColor != vec3(0.0)) {
      defaultColor = outColor;
    }
    col = vec4(defaultColor, 1.0f);
  }

  else if(barType == 2.1){
      //m = smoothstep(0.0, 0.40, xy.y);
      //col = vec4(vec3(0.85, 0.05, 0.05), m);
      //m = smoothstep(0.9, 0.60, xy.y);
      //col = vec4(vec3(0.85, 0.05, 0.05), m);
      //m = smoothstep(0.9, 0.60, xy.x);
      //col = vec4(vec3(0.85, 0.05, 0.05), m);
      //m = smoothstep(0.0, 0.40, xy.x);
      //col = vec4(vec3(0.85, 0.05, 0.05), m);

      if (xy.y < 0.90){
        xy.x -= 0.5;
        xy *= 2.5;
        float y = pow(max(0.0, abs(xy.x) * 2.0 -1.0), 2.0);
        vec3 function_col = vec3(step(xy.y, y)) + vec3(0.95, 0.05, 0.05);
        if (step(xy.y, y) == 1.0){
          col = vec4(function_col, 0.0);
        }else{
          col = vec4(function_col, 1.0);
        }
      }
      else{
        col = vec4(vec3(0.95, 0.05, 0.05), 1);
      }
      // if(xy.x > 0.0 && xy.x <= 0.3){
      //   col = vec4(vec3(0.85, 0.05, 0.05), smoothstep(0.0, 0.3, xy.x));
      // }
      // else if(xy.x >= 0.7 && xy.x < 1.0){
      //   col = vec4(vec3(0.85, 0.05, 0.05), smoothstep(1.0, 0.7, xy.x));
      // }
      // else{
      //   col = vec4(vec3(1.0, 0.05, 0.05), 1.0);
      // }

      // if (xy.y > 0.95 && xy.y <= 1.0){
      //   col *= vec4(vec3(0.85, 0.05, 0.05), smoothstep(1.0, 0.6, xy.x));
      //   col *= vec4(vec3(0.85, 0.05, 0.05), smoothstep(0.0, 0.4, xy.x));
      // }

      // col = vec4(vec3(1.0, 0.1, 0.1), 1.0);
      float x = TexCoord.x;
      float y = TexCoord.y;

      // Taper parameters
      //float maxWidth = 0.275;   // Top width
      //float minWidth = 0.1;  // Bottom width

      // Center X axis
      float center = 0.5;

      // How far from center horizontally
      float dist = abs(x - center);

      // Compute current taper width at this Y
      float taperWidth = mix(minWidth, maxWidth, y);

      // Smoothing region
      float edge = 0.10; // Try increasing from 0.005 to something larger

      // Calculate smooth alpha (falloff)
      float alpha = smoothstep(taperWidth + edge, taperWidth - edge, dist);

      // Optional: fade color by Y (e.g., gradient or darker bottom)
      vec3 baseColor = mix(vec3(0.6), vec3(1.0), y); // gradient
      //vec3 baseColor = vec3(0.20, 0.025, 0.025);
      //baseColor = mix(vec3(0.6), vec3(1.0), y);

      col = vec4(baseColor, alpha);
  }

  else if(barType == 2.2){

    opacity = smoothstep(1.0, 0.1, xy.x);
    col = vec4(0.85, 0.85, 0.85, opacity);
    //opacity = smoothstep(0.6, 0.4, xy.x);
    //col *= vec4(0.85, 0.85, 0.85, opacity);

    //col = vec4(0.85, 0.85, 0.85, 0.4);
  }

  else if(barType == 2.3){

    opacity = smoothstep(0.1, 1.0, xy.x);
    col = vec4(0.85, 0.85, 0.85, opacity);
    //opacity = smoothstep(0.6, 0.4, xy.x);
    //col *= vec4(0.85, 0.85, 0.85, opacity);

    //col = vec4(0.85, 0.85, 0.85, 0.4);
  }

  else if (barType == 2.5) {
    // This is called tapered line   
    float x = TexCoord.x;
    float y = TexCoord.y;

    // Taper parameters
    //float maxWidth = 0.275;   // Top width
    //float minWidth = 0.1;  // Bottom width

    // Center X axis
    float center = 0.5;

    // How far from center horizontally
    float dist = abs(x - center);

    // Compute current taper width at this Y
    float taperWidth = mix(minWidth, maxWidth, y);

    // Smoothing region
    float edge = 0.10; // Try increasing from 0.005 to something larger

    // Calculate smooth alpha (falloff)
    float alpha = smoothstep(taperWidth + edge, taperWidth - edge, dist);

    // Optional: fade color by Y (e.g., gradient or darker bottom)
    vec3 baseColor = mix(vec3(0.85, 0.025, 0.025), vec3(0.9, 0.025, 0.025), y); // gradient
    //vec3 baseColor = vec3(0.20, 0.025, 0.025);
    //baseColor = mix(vec3(0.6), vec3(1.0), y);

    col = vec4(baseColor, alpha);
    //col = vec4((0.1, 0.1, 0.1), alpha);
  }
  
  color = vec4(col);

};
