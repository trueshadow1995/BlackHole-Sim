#include "Planet.h"

Planet::Planet()
    : m_position(50.0f, 0.0f, 0.0f)
    , m_mass(100.0f)
    , m_radius(2.0f)
    , m_velocity(0.0f, 0.0f, 15.0f)
    , m_color(0.2f, 0.5f, 1.0f)
{
}

Planet::~Planet()
{
}

void Planet::AddTrailPoint(const glm::vec3& point)
{
    m_trail.push_back(point);
    if (m_trail.size() > MAX_TRAIL_POINTS)
    {
        m_trail.erase(m_trail.begin());
    }
}
