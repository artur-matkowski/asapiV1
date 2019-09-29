uniform sampler2D texA;
uniform float blendValue;

void main()
{
    vec4 colorA = texture2D(texA ,gl_TexCoord[0].xy);

    gl_FragColor.rgba = colorA.rgba * blendValue;
    gl_FragColor.rgba = vec4(1.0, gl_TexCoord[0].x, gl_TexCoord[0].y, 1.0);

}