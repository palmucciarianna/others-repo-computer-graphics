// Fragment shader: : Gouraud shading
// ================
#version 120

// set floating point precision


// Ouput data
varying vec3 LightingColor; 

void main()
{
   gl_FragColor = vec4(LightingColor, 1.0);
}
