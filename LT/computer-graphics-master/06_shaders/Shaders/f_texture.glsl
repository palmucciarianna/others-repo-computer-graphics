#version 120

// set floating point precision
varying vec2 _TexCoord;
// Ouput data


// Values that stay constant for the whole mesh.
uniform sampler2D textureBuffer;

void main(){

	gl_FragColor = vec4(texture2D(textureBuffer,_TexCoord).xyz, 1.0);
}
