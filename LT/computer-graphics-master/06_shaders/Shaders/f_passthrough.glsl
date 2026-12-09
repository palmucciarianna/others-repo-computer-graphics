// Fragment shader: : Passthrough shading
// ================
#version 120

// set floating point precision


// Ouput data


uniform vec4 Color;

void main()
{
   gl_FragColor = Color;
}
