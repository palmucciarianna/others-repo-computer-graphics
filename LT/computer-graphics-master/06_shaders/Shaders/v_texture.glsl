#version 120

// set floating point precision


// Input vertex data, different for all executions of this shader.
attribute vec3 position;
attribute vec3 normal;
attribute vec2 TexCoord;

// Output data ; will be interpolated for each fragment.
varying vec2 _TexCoord;

// Values that stay constant for the whole mesh.
uniform mat4 P;
uniform mat4 V;
uniform mat4 M; // position*rotation*scaling

void main(){

	// Output position of the vertex, in clip space : MVP * position
	gl_Position =  P * V * M * vec4(position,1);

	// we pass the texture coordinate to the fragment shader
	_TexCoord = TexCoord;
}
