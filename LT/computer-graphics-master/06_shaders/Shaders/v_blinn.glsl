// Vertex shader: Blinn shading
// ================
#version 120

// set floating point precision


// Input vertex data, different for all executions of this shader.
attribute vec3 aPos;
attribute vec3 aNormal;
varying vec3 E;
varying vec3 N;
varying vec3 L;
varying vec3 H;

struct PointLight{
	vec3 position;
	vec3 color;
	float power;
 };

// Values that stay constant for the whole mesh.
uniform mat4 P;
uniform mat4 V;
uniform mat4 M; // position*rotation*scaling

uniform PointLight light;


void main()
{
    gl_Position = P * V * M * vec4(aPos, 1.0);

	// Position in VCS
	vec4 eyePosition = V * M * vec4(aPos, 1.0);
	// LightPos in VCS
	vec4 eyeLightPos = V * vec4(light.position, 1.0);
	// Compute vectors H,L,N in VCS
	E = normalize(-eyePosition.xyz);
	L = normalize((eyeLightPos - eyePosition).xyz);
	N = normalize(mat3(V * M) * aNormal);
	H = normalize(L + E);
}   