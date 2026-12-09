// Vertex shader: Texture-Phong shading
// ================
#version 120

// Input vertex data, different for all executions of this shader.
attribute vec3 pos;
attribute vec3 normal;
attribute vec2 TexCoord;

// Output data
varying vec3 N;
varying vec3 E;
varying vec3 L;
varying vec2 _TexCoord;

struct PointLight {
	vec3 position;
	vec3 color;
	float power;
};

// Values that stay constant for the whole mesh.
uniform mat4 P;
uniform mat4 V;
uniform mat4 M; // position * rotation * scaling

uniform PointLight light;

void main() {
    gl_Position = P * V * M * vec4(pos, 1.0);

    vec4 objPosVCS = V * M * vec4(pos, 1.0); // Position in VCS
    vec4 lightPosVCS = V * vec4(light.position, 1.0); // LightPos in VCS

    // Compute vectors E, L, N in VCS
    E = normalize(-objPosVCS.xyz);
    L = normalize((lightPosVCS - objPosVCS).xyz);
    N = normalize(mat3(V * M) * normal);
    _TexCoord = TexCoord;
}