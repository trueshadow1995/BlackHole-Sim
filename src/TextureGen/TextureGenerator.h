#pragma once
#include <GL/glew.h>
#include <vector>
#include <glm/glm.hpp>

class TextureGenerator
{
public:
    static GLuint GeneratePlanetTexture(int width, int height);
    static GLuint GenerateSunTexture(int width, int height);
    
private:
    static float SimpleNoise(float x, float y, float z);
};
