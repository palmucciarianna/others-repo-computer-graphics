#version 330 core
out vec4 FragColor;

uniform vec4 u_Color; // Colore passato dalla CPU

void main()
{
    FragColor = u_Color; // Colore solido
}