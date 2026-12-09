// Fragment shader: Texture-Phong shading
// ================
#version 120

// set floating point precision


// Input data
varying vec3 E;
varying vec3 N;
varying vec3 L;
varying vec2 _TexCoord;

// Ouput data


struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
};

struct PointLight {
	vec3 position;
	vec3 color;
	float power;
 };

// Values that stay constant for the whole mesh.
uniform sampler2D textureBuffer;
uniform Material material;
uniform PointLight light;


void main() {
    vec3 normal = normalize(N);
    vec3 lightSourceDirection = normalize(L);
    vec3 eyePosition = normalize(E);

    // Emissive component: 0

    // Ambient component: I_a * k_a
    vec3 ambient = light.power * vec3(0);

    // Diffuse component: k_d * (l * n) * I_l
    vec3 diffuse = vec3(0) * (max(dot(normal, lightSourceDirection), 0.0)) * light.power * light.color;

    // Specular component: k_s * I_l * (v * r)^(n_s)
    vec3 specular =  material.specular * light.power * light.color * (pow(max(dot(eyePosition, reflect(-lightSourceDirection, normal)), 0.0), material.shininess));

    gl_FragColor = vec4(texture2D(textureBuffer, _TexCoord).xyz + ambient + diffuse + specular, 1.0);
}