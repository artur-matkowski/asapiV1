#version 100

attribute vec4 og_Position;
attribute vec2 og_TexCoord0;
uniform mat4 og_ModelViewMatrix;
uniform mat4 og_ProjectionMatrix;


varying vec2 texCoord0;

uniform float OffsetX;
uniform float OffsetY;

void main()
{
	texCoord0 = og_TexCoord0;
	
	gl_Position = og_ProjectionMatrix * og_ModelViewMatrix * (og_Position + vec4(OffsetX, OffsetY, 0.0, 0.0));
} 
