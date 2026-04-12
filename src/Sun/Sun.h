#pragma once
#include <glm/glm.hpp>

class Sun
{
public:
    Sun();
    ~Sun();

    // Properties
    glm::vec3 GetPosition() const { return m_position; }
    void SetPosition(const glm::vec3& pos) { m_position = pos; }
    
    float GetIntensity() const { return m_intensity; }
    void SetIntensity(float intensity) { m_intensity = intensity; }
    
    float GetRadius() const { return m_radius; }
    void SetRadius(float radius) { m_radius = radius; }

    glm::vec3 GetColor() const { return m_color; }
    void SetColor(const glm::vec3& color) { m_color = color; }

private:
    glm::vec3 m_position;
    float m_intensity;
    float m_radius;
    glm::vec3 m_color;
};
