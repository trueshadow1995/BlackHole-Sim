#version 330 core

in vec2 vTexCoord;
in float vDistance;

uniform float uTime;
uniform vec3 uColor;

out vec4 FragColor;

void main()
{
    // Create swirling pattern
    float angle = atan(vTexCoord.y, vTexCoord.x);
    float swirl = angle + uTime * 0.3;
    
    // Radial gradient for accretion disk (Interstellar-style proportions)
    float innerRadius = 1.5;
    float outerRadius = 4.0;
    float normalizedDist = (vDistance - innerRadius) / (outerRadius - innerRadius);
    
    // Fade at edges
    float alpha = smoothstep(0.0, 0.15, normalizedDist) * smoothstep(1.0, 0.7, normalizedDist);
    
    // Animated plasma pattern (more complex for realistic look)
    float noise = sin(swirl * 8.0 + vDistance * 12.0) * 0.5 + 0.5;
    noise += sin(swirl * 5.0 - vDistance * 8.0 + uTime * 2.0) * 0.3;
    noise += sin(swirl * 12.0 + vDistance * 15.0 - uTime) * 0.2;
    
    // Interstellar-style colors (orange/gold accretion disk)
    vec3 innerColor = vec3(1.0, 0.95, 0.7); // Bright hot inner edge (white-gold)
    vec3 midColor = vec3(1.0, 0.6, 0.2); // Mid section (orange)
    vec3 outerColor = vec3(0.8, 0.3, 0.1); // Cooler outer edge (dark red-orange)
    
    vec3 diskColor;
    if (normalizedDist < 0.5)
    {
        diskColor = mix(innerColor, midColor, normalizedDist * 2.0);
    }
    else
    {
        diskColor = mix(midColor, outerColor, (normalizedDist - 0.5) * 2.0);
    }
    
    // Add brightness variation from plasma
    diskColor *= (0.6 + noise * 0.4);
    
    // Doppler beaming effect: one side brighter (material moving toward/away)
    // Assuming disk rotates counter-clockwise, left side (approaching) is brighter
    float doppler = 1.0 + 0.3 * cos(angle); // Brightness varies with angle
    diskColor *= doppler;
    
    // Gravitational redshift: colors shift toward red near the black hole
    float redshift = 1.0 - smoothstep(0.0, 0.3, normalizedDist);
    diskColor = mix(diskColor, diskColor * vec3(1.2, 0.8, 0.6), redshift * 0.3);
    
    // Add photon ring effect near inner edge
    float photonRing = 1.0 - smoothstep(0.0, 0.1, normalizedDist);
    diskColor += vec3(1.0, 0.9, 0.8) * photonRing * 0.5;
    
    // Add subtle glow throughout the disk
    diskColor *= (1.0 + 0.1 * sin(uTime * 3.0 + vDistance * 5.0));
    
    FragColor = vec4(diskColor, alpha * 0.85);
}
