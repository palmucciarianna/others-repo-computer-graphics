#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

out vec3 LightingColor; // Output verso il Fragment Shader
out vec2 TexCoords;

// --- STRUTTURE DATI (Identiche al C++) ---
struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
};

struct Light {
    int type; // 0 = Directional, 1 = Point, 2 = Spot
    vec3 position;
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float constant;
    float linear;
    float quadratic;
    float cutOff;
    float outerCutOff;
};

#define MAX_LIGHTS 16

// --- UNIFORMS ---
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform vec3 viewPos;

uniform Material material;
uniform int u_ActualLightCount;
uniform Light lights[MAX_LIGHTS];
uniform int u_UseBlinn;

// Animazione
uniform float u_Time;
uniform int u_AnimationType; // 6=Wave, 7=Flag

// --- PROTOTIPI FUNZIONI ---
vec3 CalcDirLight(Light light, vec3 normal, vec3 viewDir);
vec3 CalcPointLight(Light light, vec3 normal, vec3 fragPos, vec3 viewDir);
vec3 CalcSpotLight(Light light, vec3 normal, vec3 fragPos, vec3 viewDir);

void main()
{
    // 1. GESTIONE ANIMAZIONE/DEFORMAZIONE
    // Lavoriamo su una copia locale per non modificare l'attributo originale
    vec3 pos = aPos;
    vec3 norm = aNormal; // In uno shader avanzato dovresti ricalcolare anche la normale per seguire l'onda

    // Logica Onda (Wave)
    if (u_AnimationType == 6) 
    {
        float wave = sin(pos.x * 2.0 + pos.z * 1.5 + u_Time * 2.0);
        pos.y += wave * 0.1;
    }
    // Logica Bandiera (Flag)
    else if (u_AnimationType == 7)
    {
        float wave = sin(pos.x * 3.0 + u_Time * 5.0) * pos.x;
        pos.y += wave * 0.2;
    }

    // 2. TRASFORMAZIONI GEOMETRICHE
    // Calcoliamo la posizione nel mondo (World Space) usando la posizione modificata dall'animazione
    vec4 worldPos = model * vec4(pos, 1.0);
    vec3 FragPos = vec3(worldPos);
    
    // Matrice Normali: gestisce la rotazione/scala delle normali correttamente
    vec3 Normal = normalize(mat3(transpose(inverse(model))) * norm);
    
    // Posizione finale su schermo
    gl_Position = projection * view * worldPos;
    
    // Passiamo le coordinate texture
    TexCoords = aTexCoords;

    // 3. CALCOLO ILLUMINAZIONE (GOURAUD)
    // Qui avviene la magia: calcoliamo la luce PER VERTICE invece che per pixel
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 totalLight = vec3(0.0);

    for(int i = 0; i < u_ActualLightCount; i++) {
        // Se la luce non è attiva o count è sbagliato, saltiamo (gestito da u_ActualLightCount)
        
        if(lights[i].type == 0) // Directional
            totalLight += CalcDirLight(lights[i], Normal, viewDir);
        else if(lights[i].type == 1) // Point
            totalLight += CalcPointLight(lights[i], Normal, FragPos, viewDir);
        else if(lights[i].type == 2) // Spot
            totalLight += CalcSpotLight(lights[i], Normal, FragPos, viewDir);
    }

    LightingColor = totalLight;
}

// --- IMPLEMENTAZIONE LUCI ---

vec3 CalcDirLight(Light light, vec3 normal, vec3 viewDir) {
    vec3 lightDir = normalize(-light.direction);
    
    // Diffuse
    float diff = max(dot(normal, lightDir), 0.0);
    
    // Specular
    float spec = 0.0;
    if(u_UseBlinn == 1) {
        vec3 halfwayDir = normalize(lightDir + viewDir);  
        spec = pow(max(dot(normal, halfwayDir), 0.0), material.shininess);
    } else {
        vec3 reflectDir = reflect(-lightDir, normal);
        spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    }
    
    // Risultato (Senza texture, quella la moltiplichiamo nel fragment shader)
    vec3 ambient  = light.ambient  * material.ambient;
    vec3 diffuse  = light.diffuse  * diff * material.diffuse;
    vec3 specular = light.specular * spec * material.specular;
    
    return (ambient + diffuse + specular);
}

vec3 CalcPointLight(Light light, vec3 normal, vec3 fragPos, vec3 viewDir) {
    vec3 lightDir = normalize(light.position - fragPos);
    
    // Diffuse
    float diff = max(dot(normal, lightDir), 0.0);
    
    // Specular
    float spec = 0.0;
    if(u_UseBlinn == 1) {
        vec3 halfwayDir = normalize(lightDir + viewDir);  
        spec = pow(max(dot(normal, halfwayDir), 0.0), material.shininess);
    } else {
        vec3 reflectDir = reflect(-lightDir, normal);
        spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    }
    
    // Attenuation
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));    
    
    vec3 ambient  = light.ambient  * material.ambient;
    vec3 diffuse  = light.diffuse  * diff * material.diffuse;
    vec3 specular = light.specular * spec * material.specular;
    
    return (ambient + diffuse + specular) * attenuation;
}

vec3 CalcSpotLight(Light light, vec3 normal, vec3 fragPos, vec3 viewDir) {
    vec3 lightDir = normalize(light.position - fragPos);
    
    // Diffuse
    float diff = max(dot(normal, lightDir), 0.0);
    
    // Specular
    float spec = 0.0;
    if(u_UseBlinn == 1) {
        vec3 halfwayDir = normalize(lightDir + viewDir);  
        spec = pow(max(dot(normal, halfwayDir), 0.0), material.shininess);
    } else {
        vec3 reflectDir = reflect(-lightDir, normal);
        spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    }
    
    // Attenuation
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));    
    
    // Spotlight Intensity
    float theta = dot(lightDir, normalize(-light.direction)); 
    float epsilon = light.cutOff - light.outerCutOff;
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);
    
    vec3 ambient  = light.ambient  * material.ambient;
    vec3 diffuse  = light.diffuse  * diff * material.diffuse;
    vec3 specular = light.specular * spec * material.specular;
    
    return (ambient + diffuse + specular) * attenuation * intensity;
}