#version 330 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;

uniform mat4 uWorld;
uniform mat4 uView;
uniform mat4 uProjection;

out vec3 vNormal;
out vec3 vWorldPos;

void main()
{
    vec4 worldPos = uWorld * vec4(aPosition, 1.0);
    gl_Position = uProjection * uView * worldPos;
    vNormal = aNormal;
    vWorldPos = worldPos.xyz;
}
