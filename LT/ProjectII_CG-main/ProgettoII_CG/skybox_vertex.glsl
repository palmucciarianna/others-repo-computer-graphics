#version 330 core
layout (location = 0) in vec3 aPos;

out vec3 TexCoords;

uniform mat4 projection;
uniform mat4 view;

void main()
{
    TexCoords = aPos;
    vec4 pos = projection * view * vec4(aPos, 1.0);
    
    // Ottimizzazione Depth Buffer: Z diventa W, quindi Z/W = 1.0 (profondità massima)
    gl_Position = pos.xyww;
}