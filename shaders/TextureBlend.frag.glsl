uniform sampler2D texA;
uniform sampler2D texB;

void main()
{
    vec4 colorA = texture2D(texA,gl_TexCoord[0].xy);
    vec4 colorB = texture2D(texB,gl_TexCoord[0].xy);
	vec4 color = vec4(1.0, 0.0, 0.0, 1.0);

    float fraction = 0.5;

	gl_FragColor.rgba = colorA.rgba * step(gl_TexCoord[0].x, fraction) + colorB.rgba * step(fraction, gl_TexCoord[0].x);
}
/*

varying vec2 pos;
void main()
{
    vec4 c=vec4(0.0,0.0,0.0,1.0);
    float r=length(pos);    // radius = distance to (0,0)
    if (r<=1.0)             // inside disc?
        {
        r=16.0*r;           // your range 16=4096/256
        c.g=r-floor(r);     // use only the fractional part ... %256
        }
    gl_FragColor=c;
}
*/