#version 110
attribute vec2 InTexCoord0;

varying vec2 texCoord0;

void main()
{
	texCoord0 = InTexCoord0;
	gl_Position = ftransform();
} 