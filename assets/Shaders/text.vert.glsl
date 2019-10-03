
attribute vec2 InTexCoord0;

varying vec2 texCoord0;

uniform float OffsetX;

void main()
{
	texCoord0 = InTexCoord0;
	gl_Position = gl_ModelViewProjectionMatrix * (gl_Vertex + vec4(OffsetX * 1.0, 0.0, 0.0, 0.0));
	//gl_Position = ftransform();
} 
