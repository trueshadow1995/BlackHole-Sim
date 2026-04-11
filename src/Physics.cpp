#include "Physics.h"
#include <cmath>
#include <algorithm>
#include <glm/gtc/matrix_transform.hpp>

Physics::Physics()
    : m_blackHole(nullptr)
    , m_sun(nullptr)
    , m_timeScale(1.0f)
    , m_G(6.674e-11f) // Real gravitational constant (scaled for simulation)
{
    // Scale G for better simulation visuals
    m_G = 100.0f; 
}

Physics::~Physics()
{
}

void Physics::Update(float deltaTime, float timeScale)
{
    m_timeScale = timeScale;
    float dt = deltaTime * m_timeScale;
    
    for (Planet* planet : m_planets)
    {
        UpdatePlanet(planet, dt);
    }
}

void Physics::AddPlanet(Planet* planet)
{
    m_planets.push_back(planet);
}

void Physics::CalculateGravitationalForce(const glm::vec3& pos1, float mass1,
                                           const glm::vec3& pos2, float mass2,
                                           glm::vec3& outForce)
{
    glm::vec3 direction = pos2 - pos1;
    float distance = glm::length(direction);
    
    // Avoid division by zero and extreme forces
    distance = std::max(distance, 1.0f);
    
    direction = glm::normalize(direction);
    
    float forceMagnitude = (m_G * mass1 * mass2) / (distance * distance);
    
    outForce = direction * forceMagnitude;
}

void Physics::UpdatePlanet(Planet* planet, float dt)
{
    if (!m_blackHole)
        return;
    
    glm::vec3 totalForce(0.0f, 0.0f, 0.0f);
    
    // Calculate force from black hole
    glm::vec3 bhForce;
    CalculateGravitationalForce(planet->GetPosition(), planet->GetMass(),
                               m_blackHole->GetPosition(), m_blackHole->GetMass(),
                               bhForce);
    totalForce += bhForce;
    
    // Calculate force from sun (if exists)
    // Note: Sun provides light but doesn't have gravitational mass in this simulation
    // if (m_sun)
    // {
    //     glm::vec3 sunForce;
    //     CalculateGravitationalForce(planet->GetPosition(), planet->GetMass(),
    //                                m_sun->GetPosition(), 10000.0f,
    //                                sunForce);
    //     totalForce += sunForce;
    // }
    
    // F = ma, so a = F/m
    glm::vec3 acceleration = totalForce / planet->GetMass();
    
    // Update velocity: v = v + a * dt
    glm::vec3 velocity = planet->GetVelocity();
    velocity += acceleration * dt;
    planet->SetVelocity(velocity);
    
    // Update position: p = p + v * dt
    glm::vec3 position = planet->GetPosition();
    position += velocity * dt;
    planet->SetPosition(position);
    
    // Add trail point
    planet->AddTrailPoint(position);
}
