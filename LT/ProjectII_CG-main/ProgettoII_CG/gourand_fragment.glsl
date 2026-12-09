#version 330 core
out vec4 FragColor;

in vec3 LightingColor; // Colore luce calcolato nel Vertex e interpolato qui
in vec2 TexCoords;

uniform sampler2D u_Texture;

void main()
{
    // Campiona il colore della texture
    vec4 texColor = texture(u_Texture, TexCoords);
    
    // Moltiplica la luce calcolata (Vertex) per il colore della texture (Fragment)
    // LightingColor contiene già Ambient + Diffuse + Specular
    vec3 finalColor = LightingColor * texColor.rgb;
    
    FragColor = vec4(finalColor, 1.0);
}