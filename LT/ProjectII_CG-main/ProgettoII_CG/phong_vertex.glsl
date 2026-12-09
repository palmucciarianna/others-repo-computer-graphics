#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

// --- NUOVI UNIFORM PER ANIMAZIONE ---
uniform float u_Time;         // Tempo corrente in secondi
uniform int u_AnimationType;  // 0=None, 6=Wave, 7=Flag (corrisponde al tuo enum C++)

void main()
{
    vec3 pos = aPos; // Copia locale modificabile
    vec3 norm = aNormal;

    // --- LOGICA ONDA (WAVE) ---
    // Ottimo per piani (acqua)
    if (u_AnimationType == 6) 
    {
        // Sinusoide basata su X e Z. 
        // Frequenza = 2.0, Ampiezza = 0.2, Velocità = u_Time
        float wave = sin(pos.x * 2.0 + pos.z * 1.5 + u_Time * 2.0);
        pos.y += wave * 0.1; 
        
        // (Opzionale) Ricalcolo approssimativo della normale per avere luci corrette sull'onda
        // Se l'onda sale, la normale si inclina.
        // norm.x -= cos(pos.x * 2.0 + u_Time * 2.0) * 0.2;
    }

    // --- LOGICA BANDIERA (FLAG) ---
    // Ottimo per oggetti attaccati su un lato (es. X=0 è il palo)
    if (u_AnimationType == 7)
    {
        // L'onda è più forte man mano che ci allontaniamo dall'origine (pos.x)
        // Questo simula l'attacco al palo (che resta fermo).
        float wave = sin(pos.x * 3.0 + u_Time * 5.0) * pos.x; 
        pos.y += wave * 0.2; // O pos.z se la bandiera è orientata diversamente
    }

    // Calcoli Standard
    FragPos = vec3(model * vec4(pos, 1.0)); // Usa 'pos' modificata!
    Normal = mat3(transpose(inverse(model))) * norm;
    TexCoord = aTexCoord;
    
    gl_Position = projection * view * vec4(FragPos, 1.0);
}