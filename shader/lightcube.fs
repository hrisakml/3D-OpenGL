#version 330 core
out vec4 FragColor;

uniform sampler2D texture2;
in vec2 TexCoord;

void main()
{
    FragColor = texture(texture2, TexCoord) * vec4(1.0); // set all 4 vector values to 1.0
}