#include "TextureGenerator.h"
#include <cmath>
#include <random>

float TextureGenerator::SimpleNoise(float x, float y, float z)
{
    // Simple pseudo-random noise function
    float n = sin(x * 12.9898f + y * 78.233f + z * 45.164f) * 43758.5453f;
    return n - floor(n);
}

GLuint TextureGenerator::GeneratePlanetTexture(int width, int height)
{
    std::vector<unsigned char> data(width * height * 4);
    
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            float u = (float)x / width;
            float v = (float)y / height;
            
            // Generate planet-like surface detail
            float noise = SimpleNoise(u * 10.0f, v * 10.0f, 0.0f) * 0.5f + 
                         SimpleNoise(u * 20.0f, v * 20.0f, 1.0f) * 0.25f +
                         SimpleNoise(u * 40.0f, v * 40.0f, 2.0f) * 0.125f;
            
            // Base blue planet color with variations
            unsigned char r = (unsigned char)(30 + noise * 50);
            unsigned char g = (unsigned char)(100 + noise * 80);
            unsigned char b = (unsigned char)(200 + noise * 55);
            unsigned char a = 255;
            
            int idx = (y * width + x) * 4;
            data[idx] = r;
            data[idx + 1] = g;
            data[idx + 2] = b;
            data[idx + 3] = a;
        }
    }
    
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    return texture;
}

GLuint TextureGenerator::GenerateSunTexture(int width, int height)
{
    std::vector<unsigned char> data(width * height * 4);
    
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            float u = (float)x / width - 0.5f;
            float v = (float)y / height - 0.5f;
            float dist = sqrt(u * u + v * v);
            
            // Generate plasma-like sun surface
            float noise = SimpleNoise(u * 15.0f, v * 15.0f, 0.0f) * 0.5f + 
                         SimpleNoise(u * 30.0f, v * 30.0f, 1.0f) * 0.25f;
            
            // Sun color with plasma effect
            float intensity = 1.0f - dist * 2.0f;
            intensity = glm::clamp(intensity + noise * 0.3f, 0.0f, 1.0f);
            
            unsigned char r = (unsigned char)(255 * intensity);
            unsigned char g = (unsigned char)(200 * intensity);
            unsigned char b = (unsigned char)(100 * intensity);
            unsigned char a = 255;
            
            int idx = (y * width + x) * 4;
            data[idx] = r;
            data[idx + 1] = g;
            data[idx + 2] = b;
            data[idx + 3] = a;
        }
    }
    
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    return texture;
}
