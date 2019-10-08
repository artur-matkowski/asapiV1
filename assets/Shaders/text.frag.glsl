#version 100

uniform sampler2D tex;
uniform lowp vec3 textColor;

varying lowp vec2 texCoord0;

void main()
{    
    lowp vec4 sampled = vec4(1.0, 1.0, 1.0, texture2D(tex, texCoord0.xy).r);
    gl_FragColor.rgba = vec4(textColor, 1.0) * sampled;
}  