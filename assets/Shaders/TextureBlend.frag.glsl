uniform sampler2D texA;
uniform sampler2D texB;
uniform float opacity;
uniform float blendValue;

void main()
{
    vec4 colorA = texture2D(texA,gl_TexCoord[0].xy);
    vec4 colorB = texture2D(texB,gl_TexCoord[0].xy);

    gl_FragColor.rgba = mix(colorB.rgba, colorA.rgba, blendValue) * opacity;

}