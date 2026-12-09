#version 330 core
out vec4 FragColor;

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

#define MAX_LIGHTS 16 // Deve coincidere con il break nel C++

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

uniform vec3 viewPos;
uniform Material material;
uniform sampler2D u_Texture;
uniform samplerCube skybox; // La texture del cielo
uniform float reflectivity;

// Array dinamico simulato
uniform int u_ActualLightCount;
uniform Light lights[MAX_LIGHTS];

uniform int u_UseBlinn;

// Prototipi funzioni
vec3 CalcLight(Light light, vec3 normal, vec3 viewDir, vec3 fragPos, vec3 texColor);

void main()
{
    // Campioniamo la texture una volta sola
    vec4 texData = texture(u_Texture, TexCoord);
    vec3 texColor = texData.rgb;

    
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);
    
    vec3 result = vec3(0.0);

    // Itera solo sulle luci attive
    for(int i = 0; i < u_ActualLightCount; i++) {
        if(lights[i].type == 0) { // Directional
             // (Logica direzionale semplificata per brevità, usa quella completa se ce l'hai)
             vec3 lightDir = normalize(-lights[i].direction);
             result += CalcLight(lights[i], norm, viewDir, lightDir, texColor); // Trick: passo lightDir come posizione fittizia
        } else { // Point o Spot
             vec3 lightDir = normalize(lights[i].position - FragPos);
             // Qui gestiresti Spot/Attenuation...
             result += CalcLight(lights[i], norm, viewDir, lightDir, texColor); 
        }
    }

    // Calcolo Riflessione Ambiente
    vec3 I = normalize(FragPos - viewPos);
    vec3 R = reflect(I, normalize(Normal));
    vec3 reflectionColor = texture(skybox, R).rgb;

    // Separiamo il calcolo precedente (se possibile) o usiamo una logica additiva:
    //    Colore Finale = (ColoreOggetto * (1 - Riflettività)) + (Riflesso * Riflettività) + SpeculareLuce
    
    
    // vec3 finalColor = mix(result, result * 0.5 + reflectionColor * 0.5, reflectivity);

    // Aggiungi il riflesso sopra al colore base, scalato dalla riflettività.
    vec3 finalColor = result + (reflectionColor * reflectivity * 0.5); 

    FragColor = vec4(finalColor, 1.0);
}

vec3 CalcLight(Light light, vec3 normal, vec3 viewDir, vec3 lightDir, vec3 texColor) {
    // Diffuse
    float diff = max(dot(normal, lightDir), 0.0);
    
    // Specular: QUI C'È LO SWITCH
    float spec = 0.0;
    if(u_UseBlinn == 1) {
        // BLINN-PHONG (Halfway Vector)
        vec3 halfwayDir = normalize(lightDir + viewDir);  
        spec = pow(max(dot(normal, halfwayDir), 0.0), material.shininess);
    } else {
        // PHONG (Reflect Vector)
        vec3 reflectDir = reflect(-lightDir, normal);
        spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    }
    
    // Combine (semplificato per brevità, aggiungi attenuazione se point light)
    vec3 ambient = light.ambient * material.ambient * texColor;
    vec3 diffuse = light.diffuse * diff * material.diffuse * texColor;
    vec3 specular = light.specular * spec * material.specular;
    

    return (ambient + diffuse + specular);
}