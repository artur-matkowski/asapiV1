uniform float state;
uniform vec3 color;

void main()
{
	float sinin = (state + gl_TexCoord[0].x) * 3.14 * 6.0;
    float s = 0.4 * sin(sinin) + 0.5;
    float diff = abs(gl_TexCoord[0].y - s);

    float wave = 1.0 - smoothstep(0.1, 0.15, diff);


	gl_FragColor.rgba = vec4(color.rgb, wave);

	//gl_FragColor.rgba = vec4(1.0, 0.0, 0.0, wave);
}
