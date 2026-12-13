#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
layout (location = 2) in vec2 aTexCoord;
out vec3 ourColor;
out vec3 outPos;
out vec2 TexCoord;
uniform vec3 addPos;
uniform float uTime;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    vec3 movedPos = aPos;

    movedPos.x += sin(uTime) * 0.5;
    movedPos.y += cos(uTime) * 0.5;

    gl_Position = projection * view * model * vec4(aPos, 1.0);
    ourColor = aColor;
    outPos = abs(movedPos + cos(uTime) * 0.5);
    TexCoord = aTexCoord;
}