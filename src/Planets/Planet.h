#pragma once
#include <glm/glm.hpp>
#include <vector>

class Planet
{
public:
    Planet();
    ~Planet();

    // Properties
    glm::vec3 GetPosition() const { return m_position; }
    void SetPosition(const glm::vec3& pos) { m_position = pos; }
    
    float GetMass() const { return m_mass; }
    void SetMass(float mass) { m_mass = mass; }
    
    float GetRadius() const { return m_radius; }
    void SetRadius(float radius) { m_radius = radius; }
    
    glm::vec3 GetVelocity() const { return m_velocity; }
    void SetVelocity(const glm::vec3& vel) { m_velocity = vel; }

    glm::vec3 GetColor() const { return m_color; }
    void SetColor(const glm::vec3& color) { m_color = color; }

    // Orbit trail
    void AddTrailPoint(const glm::vec3& point);
    const std::vector<glm::vec3>& GetTrail() const { return m_trail; }
    void ClearTrail() { m_trail.clear(); }

private:
    glm::vec3 m_position;
    float m_mass;
    float m_radius;
    glm::vec3 m_velocity;
    glm::vec3 m_color;
    std::vector<glm::vec3> m_trail;
    static const size_t MAX_TRAIL_POINTS = 500;
};
