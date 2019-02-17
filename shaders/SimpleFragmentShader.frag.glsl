uniform sampler2D tex;

void main()
{
	//vec4 color = texture2D(tex,gl_TexCoord[0].xy);
	vec4 color = vec4(1.0, 0.0, 0.0, 1.0);
	gl_FragColor.rgba = color.rgba * gl_TexCoord[0].x;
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