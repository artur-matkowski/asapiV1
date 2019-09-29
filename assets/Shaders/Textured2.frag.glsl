#version 110
uniform sampler2D texA;
uniform float blendValue;

varying vec2 texCoord0;

void main()
{
    vec4 colorA = texture2D(texA ,texCoord0.xy);

    gl_FragColor.rgba = colorA.rgba * blendValue;
    //gl_FragColor.rgba = vec4(1.0, texCoord0.x, texCoord0.y, 1.0);

}