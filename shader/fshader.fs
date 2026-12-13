#version 330 core
out vec4 FragColor;
in vec3 ourColor;
in vec3 outPos;
in vec2 TexCoord;

uniform sampler2D ourTexture;
uniform sampler2D texture1;
uniform sampler2D texture2;
uniform float uTime;

void main(){
    float sinTime = (sin(uTime) + 1) / 2;
    vec4 color = vec4(ourColor, 1.0);
    FragColor = mix(texture(texture1, TexCoord), texture(texture2, TexCoord), 1);
}