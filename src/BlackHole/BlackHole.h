#pragma once
#include <glm/glm.hpp>

class BlackHole
{
public:
    BlackHole();
    ~BlackHole();

    // Properties
    glm::vec3 GetPosition() const { return m_position; }
    void SetPosition(const glm::vec3& pos) { m_position = pos; }
    
    float GetMass() const { return m_mass; }
    void SetMass(float mass) { m_mass = mass; }
    
    float GetRadius() const { return m_radius; }
    void SetRadius(float radius) { m_radius = radius; }

    glm::vec3 GetColor() const { return m_color; }
    void SetColor(const glm::vec3& color) { m_color = color; }

private:
    glm::vec3 m_position;
    float m_mass;
    float m_radius;
    glm::vec3 m_color;
};
