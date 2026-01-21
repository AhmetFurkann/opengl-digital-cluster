#shader vertex
#version 330 core

layout(location = 0) in vec2 aPos;
uniform mat4 transform;
uniform mat4 projection;

void main()
{
    gl_Position = projection * transform * vec4(aPos, 0.0f, 1.0f);
    // I have spend one hour to figure out.
    // If the glEnable(GL_PROGRAM_POINT_SIZE); not called it will draw 1 pixel square
    // hard to see it!
    gl_PointSize = 10.0f; // Size in pixels
}


#shader fragment
#version 330 core

out vec4 FragColor;

void main()
{

    FragColor = vec4(1.0f, 0.0f, 0.0f, 1.0f); // Red
}