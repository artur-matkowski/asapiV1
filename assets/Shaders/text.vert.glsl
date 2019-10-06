
attribute vec4 og_Position;
attribute vec2 og_TexCoord0;
uniform mat4 og_ModelViewMatrix;
uniform mat4 og_ProjectionMatrix;


varying vec2 texCoord0;

uniform float OffsetX;

void main()
{
	texCoord0 = og_TexCoord0;
	//gl_Position = gl_ModelViewProjectionMatrix * (gl_Vertex + vec4(OffsetX * 1.0, 0.0, 0.0, 0.0));
	gl_Position = og_ProjectionMatrix * og_ModelViewMatrix * (gl_Vertex + vec4(OffsetX * 1.0, 0.0, 0.0, 0.0));
} 
