#version 330 core

in vec3 vNormal;
in vec3 vWorldPos;

uniform vec4 uColor;
uniform vec3 uLightPos;
uniform float uLightIntensity;
uniform vec3 uViewPos;
uniform float uShininess;
uniform float uSpecularStrength;

out vec4 FragColor;

void main()
{
    vec3 normal = normalize(vNormal);
    vec3 lightDir = normalize(uLightPos - vWorldPos);
    vec3 viewDir = normalize(uViewPos - vWorldPos);
    vec3 reflectDir = reflect(-lightDir, normal);
    
    // Ambient light for base visibility
    vec3 ambient = vec3(0.3);
    
    // Diffuse lighting
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = vec3(uLightIntensity) * diff;
    
    // Specular lighting (Phong)
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), uShininess);
    vec3 specular = uSpecularStrength * spec * vec3(uLightIntensity);
    
    // Rim lighting for atmospheric effect
    float rim = 1.0 - max(dot(viewDir, normal), 0.0);
    rim = smoothstep(0.6, 1.0, rim);
    vec3 rimColor = rim * uColor.rgb * 0.5;
    
    vec3 lighting = ambient + diffuse + specular + rimColor;
    
    FragColor = vec4(lighting * uColor.rgb, uColor.a);
}
