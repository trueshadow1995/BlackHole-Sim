#pragma once
#include <glm/glm.hpp>
#include <vector>

struct Star
{
    glm::vec3 position;
    float brightness;
    float size;
};

class Starfield
{
public:
    Starfield();
    ~Starfield();

    void Generate(int numStars, float radius);
    const std::vector<Star>& GetStars() const { return m_stars; }

private:
    std::vector<Star> m_stars;
};
