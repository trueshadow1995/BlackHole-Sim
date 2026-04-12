#pragma once
#include <glm/glm.hpp>
#include "Planets/Planet.h"
#include "Sun/Sun.h"
#include <BlackHole/BlackHole.h>

class Physics
{
public:
    Physics();
    ~Physics();

    void Update(float deltaTime, float timeScale);
    
    void SetBlackHole(BlackHole* blackHole) { m_blackHole = blackHole; }
    void AddPlanet(Planet* planet);
    void SetSun(Sun* sun) { m_sun = sun; }

    void SetTimeScale(float scale) { m_timeScale = scale; }
    float GetTimeScale() const { return m_timeScale; }

    void SetGravitationalConstant(float G) { m_G = G; }
    float GetGravitationalConstant() const { return m_G; }

private:
    void CalculateGravitationalForce(const glm::vec3& pos1, float mass1, 
                                     const glm::vec3& pos2, float mass2,
                                     glm::vec3& outForce);
    void UpdatePlanet(Planet* planet, float dt);

    BlackHole* m_blackHole;
    std::vector<Planet*> m_planets;
    Sun* m_sun;
    
    float m_timeScale;
    float m_G; // Gravitational constant
};
