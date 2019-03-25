uniform float state;
uniform vec3 color;

void main()
{
    float s = 0.8 * sin((state + gl_TexCoord[0].x) * 3.14 * 6) * 0.5 + 0.5;
    float diff = abs(gl_TexCoord[0].y - s);

    float wave = 1.0 - smoothstep(0.1, 0.15, diff);


	gl_FragColor.rgba = vec4(color.rgb, wave);
}