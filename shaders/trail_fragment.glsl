#version 330 core

uniform vec3 uColor;
uniform int uTrailIndex;
uniform int uTrailLength;

out vec4 FragColor;

void main()
{
    // Fade effect based on position in trail
    float alpha = float(uTrailIndex) / float(uTrailLength);
    alpha = pow(alpha, 0.5); // Nonlinear fade for smoother look
    
    FragColor = vec4(uColor, alpha * 0.8);
}
