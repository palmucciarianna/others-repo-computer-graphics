#version 330 core
out vec4 FragColor;

in vec3 Normal;
in vec3 Position;

uniform vec3 viewPos;
uniform samplerCube skybox;

void main()
{             
    // 1. Calcola vettore incidente I (dalla camera al punto)
    vec3 I = normalize(Position - viewPos);
    
    // 2. Calcola vettore riflesso R
    vec3 R = reflect(I, normalize(Normal));
    
    // 3. Campiona la cubemap usando R
    FragColor = texture(skybox, R);
}