
uniform sampler2D tex;
uniform vec3 textColor;

varying vec2 texCoord0;

void main()
{    
    vec4 sampled = vec4(1.0, 1.0, 1.0, texture2D(tex, texCoord0.xy).r);
    gl_FragColor.rgba = vec4(textColor, 1.0) * sampled;
}  