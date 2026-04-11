#version 330 core

in float vBrightness;
out vec4 FragColor;

void main()
{
    // Circular point
    vec2 coord = gl_PointCoord - vec2(0.5);
    float dist = length(coord);
    if (dist > 0.5)
        discard;
    
    // Soft edge
    float alpha = 1.0 - smoothstep(0.3, 0.5, dist);
    
    FragColor = vec4(vec3(1.0), alpha * vBrightness);
}
