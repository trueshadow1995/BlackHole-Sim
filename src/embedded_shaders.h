#pragma once

const char* SHADER_accretion_disk_fragment_glsl = R"glsl(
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

)glsl";

const char* SHADER_accretion_disk_vertex_glsl = R"glsl(
#version 330 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec2 aTexCoord;

uniform mat4 uWorld;
uniform mat4 uView;
uniform mat4 uProjection;
uniform float uTime;

out vec2 vTexCoord;
out float vDistance;

void main()
{
    vec4 worldPos = uWorld * vec4(aPosition, 1.0);
    gl_Position = uProjection * uView * worldPos;
    
    vTexCoord = aTexCoord;
    vDistance = length(aPosition.xz);
}

)glsl";

const char* SHADER_blackhole_main_frag = R"glsl(
#version 330 core

const float PI = 3.14159265359;
const float EPSILON = 0.0001;
const float INFINITY = 1000000.0;

out vec4 fragColor;

uniform vec2 resolution;
uniform float time;

uniform vec3 camPos;
uniform vec3 camTarget;

uniform float blackholeRadius;
uniform float blackholeMass;

uniform samplerCube galaxy;
uniform sampler2D colorMap;

struct Ring {
  vec3 center;
  vec3 normal;
  float innerRadius;
  float outerRadius;
  float rotateSpeed;
};

///----
/// Simplex 3D Noise
/// by Ian McEwan, Ashima Arts
// ACES Filmic Tone Mapping
vec3 ACESFilm(vec3 x) {
  float a = 2.51f;
  float b = 0.03f;
  float c = 2.43f;
  float d = 0.59f;
  float e = 0.14f;
  return clamp((x * (a * x + b)) / (x * (c * x + d) + e), 0.0, 1.0);
}

// Quick hash for ray jittering (dithering)
float hash(vec2 p) {
  p = fract(p * vec2(123.34, 456.21));
  p += dot(p, p + 45.32);
  return fract(p.x * p.y);
}

// Simplex 3D Noise by Ian McEwan, Ashima Arts
vec4 permute(vec4 x) { return mod(((x * 34.0) + 1.0) * x, 289.0); }
vec4 taylorInvSqrt(vec4 r) { return 1.79284291400159 - 0.85373472095314 * r; }

float snoise(vec3 v) {
  const vec2 C = vec2(1.0 / 6.0, 1.0 / 3.0);
  const vec4 D = vec4(0.0, 0.5, 1.0, 2.0);

  vec3 i = floor(v + dot(v, C.yyy));
  vec3 x0 = v - i + dot(i, C.xxx);

  vec3 g = step(x0.yzx, x0.xyz);
  vec3 l = 1.0 - g;
  vec3 i1 = min(g.xyz, l.zxy);
  vec3 i2 = max(g.xyz, l.zxy);

  vec3 x1 = x0 - i1 + 1.0 * C.xxx;
  vec3 x2 = x0 - i2 + 2.0 * C.xxx;
  vec3 x3 = x0 - 1. + 3.0 * C.xxx;

  i = mod(i, 289.0);
  vec4 p = permute(permute(permute(i.z + vec4(0.0, i1.z, i2.z, 1.0)) + i.y +
                           vec4(0.0, i1.y, i2.y, 1.0)) +
                   i.x + vec4(0.0, i1.x, i2.x, 1.0));

  float n_ = 1.0 / 7.0;
  vec3 ns = n_ * D.wyz - D.xzx;

  vec4 j = p - 49.0 * floor(p * ns.z * ns.z);

  vec4 x_ = floor(j * ns.z);
  vec4 y_ = floor(j - 7.0 * x_);

  vec4 x = x_ * ns.x + ns.yyyy;
  vec4 y = y_ * ns.x + ns.yyyy;
  vec4 h = 1.0 - abs(x) - abs(y);

  vec4 b0 = vec4(x.xy, y.xy);
  vec4 b1 = vec4(x.zw, y.zw);

  vec4 s0 = floor(b0) * 2.0 + 1.0;
  vec4 s1 = floor(b1) * 2.0 + 1.0;
  vec4 sh = -step(h, vec4(0.0));

  vec4 a0 = b0.xzyw + s0.xzyw * sh.xxyy;
  vec4 a1 = b1.xzyw + s1.xzyw * sh.zzww;

  vec3 p0 = vec3(a0.xy, h.x);
  vec3 p1 = vec3(a0.zw, h.y);
  vec3 p2 = vec3(a1.xy, h.z);
  vec3 p3 = vec3(a1.zw, h.w);

  vec4 norm = taylorInvSqrt(vec4(dot(p0, p0), dot(p1, p1), dot(p2, p2), dot(p3, p3)));
  p0 *= norm.x;
  p1 *= norm.y;
  p2 *= norm.z;
  p3 *= norm.w;

  vec4 m = max(0.6 - vec4(dot(x0, x0), dot(x1, x1), dot(x2, x2), dot(x3, x3)), 0.0);
  m = m * m;
  return 42.0 * dot(m * m, vec4(dot(p0, x0), dot(p1, x1), dot(p2, x2), dot(p3, x3)));
}

vec3 accel(float h2, vec3 pos) {
  float r2 = dot(pos, pos);
  float r5 = pow(r2, 2.5);
  vec3 acc = -1.5 * h2 * pos / r5;
  return acc;
}

vec3 toSpherical(vec3 p) {
  float rho = sqrt((p.x * p.x) + (p.y * p.y) + (p.z * p.z));
  float theta = atan(p.z, p.x);
  float phi = asin(p.y / rho);
  return vec3(rho, theta, phi);
}

// Quaternion rotation functions
vec4 quadFromAxisAngle(vec3 axis, float angle) {
  vec4 qr;
  float half_angle = (angle * 0.5) * 3.14159 / 180.0;
  qr.x = axis.x * sin(half_angle);
  qr.y = axis.y * sin(half_angle);
  qr.z = axis.z * sin(half_angle);
  qr.w = cos(half_angle);
  return qr;
}

vec4 quadConj(vec4 q) { return vec4(-q.x, -q.y, -q.z, q.w); }

vec4 quat_mult(vec4 q1, vec4 q2) {
  vec4 qr;
  qr.x = (q1.w * q2.x) + (q1.x * q2.w) + (q1.y * q2.z) - (q1.z * q2.y);
  qr.y = (q1.w * q2.y) - (q1.x * q2.z) + (q1.y * q2.w) + (q1.z * q2.x);
  qr.z = (q1.w * q2.z) + (q1.x * q2.y) - (q1.y * q2.x) + (q1.z * q2.w);
  qr.w = (q1.w * q2.w) - (q1.x * q2.x) - (q1.y * q2.y) - (q1.z * q2.z);
  return qr;
}

vec3 rotateVector(vec3 position, vec3 axis, float angle) {
  vec4 qr = quadFromAxisAngle(axis, angle);
  vec4 qr_conj = quadConj(qr);
  vec4 q_pos = vec4(position.x, position.y, position.z, 0);
  vec4 q_tmp = quat_mult(qr, q_pos);
  qr = quat_mult(q_tmp, qr_conj);
  return vec3(qr.x, qr.y, qr.z);
}

// Exactly Rossning92's adiskColor logic
void adiskColor(vec3 pos, inout vec3 color, inout float alpha) {
  float innerRadius = 2.6;
  float outerRadius = 12.0;
  float adiskHeight = 0.55;
  float adiskDensityV = 2.0;
  float adiskDensityH = 4.0;
  float adiskNoiseLOD = 5.0;
  float adiskNoiseScale = 0.8;
  float adiskSpeed = 0.5;
  float adiskLit = 0.25;

  float density = max(0.0, 1.0 - length(pos.xyz / vec3(outerRadius, adiskHeight, outerRadius)));
  if (density < 0.001) return;

  density *= pow(1.0 - abs(pos.y) / adiskHeight, adiskDensityV);
  density *= smoothstep(innerRadius, innerRadius * 1.1, length(pos));

  if (density < 0.001) return;

  vec3 sphericalCoord = toSpherical(pos);
  sphericalCoord.y *= 2.0;
  sphericalCoord.z *= 4.0;

  density *= 1.0 / pow(sphericalCoord.x, adiskDensityH);
  density *= 16000.0;

  float noise = 1.0;
  for (int i = 0; i < int(adiskNoiseLOD); i++) {
    noise *= 0.5 * snoise(sphericalCoord * pow(i, 2) * adiskNoiseScale) + 0.5;
    if (i % 2 == 0) {
      sphericalCoord.y += time * adiskSpeed;
    } else {
      sphericalCoord.y -= time * adiskSpeed;
    }
  }

  vec3 dustColor = texture(colorMap, vec2(sphericalCoord.x / 12.0, 0.5)).rgb;
  color += density * adiskLit * dustColor * alpha * abs(noise); 
}

mat3 lookAt(vec3 origin, vec3 target, float roll) {
  vec3 rr = vec3(sin(roll), cos(roll), 0.0);
  vec3 ww = normalize(target - origin);
  vec3 uu = normalize(cross(ww, rr));
  vec3 vv = normalize(cross(uu, ww));
  return mat3(uu, vv, ww);
}

// Exactly his trace logic
vec3 traceColor(vec3 pos, vec3 dir) {
  vec3 color = vec3(0.0);
  float alpha = 1.0;

  // FAST FORWARD OPTIMIZATION
  // If the user zooms out far, jump straight to the action boundary!
  float distToCenter = length(pos);
  if (distToCenter > 28.0) {
      float b = 2.0 * dot(pos, dir);
      float c = distToCenter * distToCenter - (28.0 * 28.0);
      float desc = b * b - 4.0 * c;
      if (desc > 0.0) {
          float t = (-b - sqrt(desc)) / 2.0;
          if (t > 0.0) {
              pos += dir * t; // Fast-forward through empty space!
          } else {
              // Ray starts outside and points completely away
              vec3 bgDir = rotateVector(dir, vec3(0.0, 1.0, 0.0), time * 0.1);
              return texture(galaxy, bgDir).rgb;
          }
      } else {
          // Ray completely misses the gravity sphere
          vec3 bgDir = rotateVector(dir, vec3(0.0, 1.0, 0.0), time * 0.1);
          return texture(galaxy, bgDir).rgb;
      }
  }

  float STEP_SIZE = 0.1;
  dir *= STEP_SIZE;

  // Initial values
  vec3 h = cross(pos, dir);
  float h2 = dot(h, h);

  for (int i = 0; i < 300; i++) {
    // Gravitational lensing acceleration
    vec3 acc = accel(h2, pos);
    dir += acc;

    // Reach event horizon 
    if (dot(pos, pos) < 1.0) {
      return color;
    }

    adiskColor(pos, color, alpha);
    pos += dir;
  }

  // Sample skybox color
  vec3 bgDir = normalize(dir);
  bgDir = rotateVector(bgDir, vec3(0.0, 1.0, 0.0), time * 0.1);
  color += texture(galaxy, bgDir).rgb * alpha;
  
  return color;
}

// Rossning92's ACES Tonemapping function from tonemapping.frag
vec3 aces(vec3 x) {
  const float a = 2.51;
  const float b = 0.03;
  const float c = 2.43;
  const float d = 0.59;
  const float e = 0.14;
  return clamp((x * (a * x + b)) / (x * (c * x + d) + e), 0.0, 1.0);
}

void main() {
  vec2 uv = (gl_FragCoord.xy / resolution.xy) - vec2(0.5);
  uv.x *= resolution.x / resolution.y;

  mat3 view = lookAt(camPos, camTarget, 0.0);

  vec3 dir = normalize(vec3(-uv.x, uv.y, 1.0)); 
  dir = view * dir;

  // We mathematically reduce the universe to radius 1.0 
  // However, if the user zooms very close (or inflates the UI radius massively), 
  // they enter the disk. The min clamp keeps the camera safely outside the outer radius (12.0). 
  float distSafeguard = max(length(camPos) / max(blackholeRadius, 0.001), 16.0);
  vec3 scaledCamPos = normalize(camPos) * distSafeguard;

  // Trace Ray with direct output as requested
  vec3 rawColor = traceColor(scaledCamPos, dir);
  
  // Apply his exact Post-Processing ACES Tonemap to prevent blowing out into pure white
  fragColor.rgb = aces(rawColor);
  fragColor.rgb = pow(fragColor.rgb, vec3(1.0 / 2.2));
  fragColor.a = 1.0;
}


)glsl";

const char* SHADER_blackhole_main_vert = R"glsl(
#version 330 core

layout(location = 0) in vec2 position;

void main() {
    gl_Position = vec4(position, 0.0, 1.0);
}

)glsl";

const char* SHADER_fragment_shader_glsl = R"glsl(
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

)glsl";

const char* SHADER_lensing_fragment_glsl = R"glsl(
#version 330 core

in vec2 vTexCoord;

uniform vec3 uCameraPos;
uniform vec3 uCameraDir;
uniform vec3 uCameraUp;
uniform vec3 uCameraRight;
uniform vec3 uBlackHolePos;
uniform float uBlackHoleRadius;
uniform float uBlackHoleMass;
uniform float uTime;
uniform vec2 uResolution;

out vec4 FragColor;

const float PI = 3.14159265359;
const float EPSILON = 0.0001;
const float INFINITY = 1000000.0;

// Simplex 3D Noise
vec4 permute(vec4 x) { return mod(((x * 34.0) + 1.0) * x, 289.0); }
vec4 taylorInvSqrt(vec4 r) { return 1.79284291400159 - 0.85373472095314 * r; }

float snoise(vec3 v) {
    const vec2 C = vec2(1.0 / 6.0, 1.0 / 3.0);
    const vec4 D = vec4(0.0, 0.5, 1.0, 2.0);
    vec3 i = floor(v + dot(v, C.yyy));
    vec3 x0 = v - i + dot(i, C.xxx);
    vec3 g = step(x0.yzx, x0.xyz);
    vec3 l = 1.0 - g;
    vec3 i1 = min(g.xyz, l.zxy);
    vec3 i2 = max(g.xyz, l.zxy);
    vec3 x1 = x0 - i1 + 1.0 * C.xxx;
    vec3 x2 = x0 - i2 + 2.0 * C.xxx;
    vec3 x3 = x0 - 1. + 3.0 * C.xxx;
    i = mod(i, 289.0);
    vec4 p = permute(permute(permute(i.z + vec4(0.0, i1.z, i2.z, 1.0)) + i.y +
                           vec4(0.0, i1.y, i2.y, 1.0)) +
                   i.x + vec4(0.0, i1.x, i2.x, 1.0));
    float n_ = 1.0 / 7.0;
    vec3 ns = n_ * D.wyz - D.xzx;
    vec4 j = p - 49.0 * floor(p * ns.z * ns.z);
    vec4 x_ = floor(j * ns.z);
    vec4 y_ = floor(j - 7.0 * x_);
    vec4 x = x_ * ns.x + ns.yyyy;
    vec4 y = y_ * ns.x + ns.yyyy;
    vec4 h = 1.0 - abs(x) - abs(y);
    vec4 b0 = vec4(x.xy, y.xy);
    vec4 b1 = vec4(x.zw, y.zw);
    vec4 s0 = floor(b0) * 2.0 + 1.0;
    vec4 s1 = floor(b1) * 2.0 + 1.0;
    vec4 sh = -step(h, vec4(0.0));
    vec4 a0 = b0.xzyw + s0.xzyw * sh.xxyy;
    vec4 a1 = b1.xzyw + s1.xzyw * sh.zzww;
    vec3 p0 = vec3(a0.xy, h.x);
    vec3 p1 = vec3(a0.zw, h.y);
    vec3 p2 = vec3(a1.xy, h.z);
    vec3 p3 = vec3(a1.zw, h.w);
    vec4 norm = taylorInvSqrt(vec4(dot(p0, p0), dot(p1, p1), dot(p2, p2), dot(p3, p3)));
    p0 *= norm.x;
    p1 *= norm.y;
    p2 *= norm.z;
    p3 *= norm.w;
    vec4 m = max(0.6 - vec4(dot(x0, x0), dot(x1, x1), dot(x2, x2), dot(x3, x3)), 0.0);
    m = m * m;
    return 42.0 * dot(m * m, vec4(dot(p0, x0), dot(p1, x1), dot(p2, x2), dot(p3, x3)));
}

// Gravitational acceleration from rossning92/Blackhole (reduced strength)
vec3 accel(float h2, vec3 pos) {
    float r2 = dot(pos, pos);
    float r5 = pow(r2, 2.5);
    vec3 acc = -1.5 * h2 * pos / r5 * 0.001; // Reduced from 1.0 to 0.001
    return acc;
}

// lookAt function from rossning92/Blackhole
mat3 lookAt(vec3 origin, vec3 target, float roll) {
    vec3 rr = vec3(sin(roll), cos(roll), 0.0);
    vec3 ww = normalize(target - origin);
    vec3 uu = normalize(cross(ww, rr));
    vec3 vv = normalize(cross(uu, ww));
    return mat3(uu, vv, ww);
}

// Convert to spherical coordinates
vec3 toSpherical(vec3 p) {
    float rho = sqrt((p.x * p.x) + (p.y * p.y) + (p.z * p.z));
    float theta = atan(p.z, p.x);
    float phi = asin(p.y / rho);
    return vec3(rho, theta, phi);
}

// Procedural starfield
vec3 sampleStarfield(vec3 dir) {
    vec2 uv = vec2(0.5 + atan(dir.z, dir.x) / 6.28318, 0.5 - asin(dir.y) / 3.14159);
    float noise = fract(sin(dot(uv, vec2(12.9898, 78.233))) * 43758.5453);
    float star = step(0.998, noise) * 1.2;
    return vec3(star);
}

// Accretion disk color (adapted from rossning92)
void adiskColor(vec3 pos, inout vec3 color, inout float alpha) {
    float innerRadius = uBlackHoleRadius * 1.5;
    float outerRadius = uBlackHoleRadius * 4.0;
    float adiskHeight = uBlackHoleRadius * 0.2;
    
    float density = max(0.0, 1.0 - length(pos.xyz / vec3(outerRadius, adiskHeight, outerRadius)));
    if (density < 0.001) return;
    
    density *= pow(1.0 - abs(pos.y) / adiskHeight, 1.0);
    density *= smoothstep(innerRadius, innerRadius * 1.1, length(pos));
    
    if (density < 0.001) return;
    
    vec3 sphericalCoord = toSpherical(pos);
    sphericalCoord.y *= 2.0;
    sphericalCoord.z *= 4.0;
    
    density *= 1.0 / pow(sphericalCoord.x, 1.0);
    density *= 16000.0;
    
    float noise = 1.0;
    for (int i = 0; i < 5; i++) {
        noise *= 0.5 * snoise(sphericalCoord * pow(float(i), 2.0) * 1.0) + 0.5;
        if (i % 2 == 0) {
            sphericalCoord.y += uTime * 0.5;
        } else {
            sphericalCoord.y -= uTime * 0.5;
        }
    }
    
    // Procedural color based on distance
    float t = (length(pos) - innerRadius) / (outerRadius - innerRadius);
    vec3 innerColor = vec3(1.0, 0.9, 0.7);
    vec3 outerColor = vec3(1.0, 0.5, 0.2);
    vec3 dustColor = mix(innerColor, outerColor, t);
    
    color += density * 0.5 * dustColor * alpha * abs(noise);
}

// Ray tracing with gravitational lensing (from rossning92/Blackhole)
vec3 traceColor(vec3 pos, vec3 dir) {
    vec3 color = vec3(0.0);
    float alpha = 1.0;
    
    float STEP_SIZE = 1.0; // Increased from 0.1 to 1.0
    dir *= STEP_SIZE;
    
    vec3 h = cross(pos, dir);
    float h2 = dot(h, h);
    
    for (int i = 0; i < 300; i++) {
        // Gravitational lensing
        vec3 acc = accel(h2, pos);
        dir += acc;
        
        // Event horizon
        if (dot(pos, pos) < uBlackHoleRadius * uBlackHoleRadius) {
            return color;
        }
        
        // Accretion disk
        adiskColor(pos, color, alpha);
        
        pos += dir;
    }
    
    // Sample starfield
    color += sampleStarfield(dir) * alpha;
    return color;
}

void main() {
    vec2 uv = vTexCoord * 2.0 - 1.0;
    uv.x *= uResolution.x / uResolution.y;
    
    vec3 dir = normalize(vec3(-uv.x, uv.y, 1.0));
    vec3 pos = uCameraPos;
    
    // Use lookAt function to create view matrix
    mat3 view = lookAt(uCameraPos, uBlackHolePos, 0.0);
    dir = view * dir;
    
    FragColor.rgb = traceColor(pos, dir);
    FragColor.a = 1.0;
}

)glsl";

const char* SHADER_lensing_vertex_glsl = R"glsl(
#version 330 core

layout(location = 0) in vec2 aPosition;

out vec2 vTexCoord;

void main()
{
    gl_Position = vec4(aPosition, 0.0, 1.0);
    vTexCoord = aPosition * 0.5 + 0.5;
}

)glsl";

const char* SHADER_star_fragment_glsl = R"glsl(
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

)glsl";

const char* SHADER_star_vertex_glsl = R"glsl(
#version 330 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in float aBrightness;
layout(location = 2) in float aSize;

uniform mat4 uView;
uniform mat4 uProjection;

out float vBrightness;

void main()
{
    gl_Position = uProjection * uView * vec4(aPosition, 1.0);
    gl_PointSize = aSize * (1000.0 / length(uView * vec4(aPosition, 1.0)));
    vBrightness = aBrightness;
}

)glsl";

const char* SHADER_trail_fragment_glsl = R"glsl(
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

)glsl";

const char* SHADER_trail_vertex_glsl = R"glsl(
#version 330 core

layout(location = 0) in vec3 aPosition;

uniform mat4 uWorld;
uniform mat4 uView;
uniform mat4 uProjection;

out vec3 vWorldPos;

void main()
{
    vec4 worldPos = uWorld * vec4(aPosition, 1.0);
    gl_Position = uProjection * uView * worldPos;
    vWorldPos = worldPos.xyz;
}

)glsl";

const char* SHADER_vertex_shader_glsl = R"glsl(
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

)glsl";


