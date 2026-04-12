#include "Starfield.h"
#include <random>
#include <glm/gtc/matrix_transform.hpp>

Starfield::Starfield()
{
}

Starfield::~Starfield()
{
}

void Starfield::Generate(int numStars, float radius)
{
    m_stars.clear();
    m_stars.reserve(numStars);
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(-radius, radius);
    std::uniform_real_distribution<float> brightnessDist(0.3f, 1.0f);
    std::uniform_real_distribution<float> sizeDist(0.5f, 2.0f);
    
    for (int i = 0; i < numStars; ++i)
    {
        Star star;
        star.position.x = dist(gen);
        star.position.y = dist(gen);
        star.position.z = dist(gen);
        
        // Push stars away from center
        float len = glm::length(star.position);
        if (len < radius * 0.3f)
        {
            star.position = glm::normalize(star.position) * (radius * 0.3f + 10.0f);
        }
        
        star.brightness = brightnessDist(gen);
        star.size = sizeDist(gen);
        
        m_stars.push_back(star);
    }
}
