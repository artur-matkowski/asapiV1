#version 100

uniform sampler2D tex;
uniform lowp vec3 textColor;

varying lowp vec2 texCoord0;

void main()
{    
    lowp vec4 sampled = texture2D(tex, texCoord0.xy);
    //gl_FragColor.rgba = vec4(textColor, 1.0) * sampled;
    gl_FragColor.rgba = sampled;
}  