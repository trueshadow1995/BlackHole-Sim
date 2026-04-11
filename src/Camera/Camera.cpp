#include "Camera.h"
#include <cmath>
#include <algorithm>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

Camera::Camera()
    : m_position(0.0f, 30.0f, -100.0f)
    , m_forward(0.0f, 0.0f, 1.0f)
    , m_right(1.0f, 0.0f, 0.0f)
    , m_up(0.0f, 1.0f, 0.0f)
    , m_yaw(0.0f)
    , m_pitch(0.0f)
    , m_mode(CameraMode::FreeFly)
    , m_orbitTarget(0.0f, 0.0f, 0.0f)
    , m_orbitDistance(100.0f)
    , m_orbitAngle(0.0f)
    , m_orbitSpeed(0.5f)
    , m_orbitHeight(30.0f)
{
    m_viewMatrix = glm::mat4(1.0f);
    m_projectionMatrix = glm::mat4(1.0f);
    UpdateViewMatrix();
}

Camera::~Camera()
{
}

void Camera::Update(float deltaTime)
{
    if (m_mode == CameraMode::FreeFly)
    {
        UpdateFreeFly(deltaTime);
    }
    else
    {
        UpdateOrbit(deltaTime);
    }
    UpdateViewMatrix();
}

glm::mat4 Camera::GetViewMatrix() const
{
    return m_viewMatrix;
}

glm::mat4 Camera::GetProjectionMatrix() const
{
    return m_projectionMatrix;
}

void Camera::SetLookAt(const glm::vec3& target)
{
    m_forward = glm::normalize(target - m_position);
    m_right = glm::normalize(glm::cross(m_forward, m_up));
    m_up = glm::normalize(glm::cross(m_right, m_forward));
    UpdateViewMatrix();
}

void Camera::SetProjection(float fov, float aspect, float nearZ, float farZ)
{
    m_projectionMatrix = glm::perspective(glm::radians(fov), aspect, nearZ, farZ);
}

void Camera::UpdateViewMatrix()
{
    glm::vec3 lookAt = m_position + m_forward;
    m_viewMatrix = glm::lookAt(m_position, lookAt, m_up);
}

void Camera::UpdateFreeFly(float deltaTime)
{
    // Free fly camera is updated via input methods
}

void Camera::UpdateOrbit(float deltaTime)
{
    m_orbitAngle += m_orbitSpeed * deltaTime;
    
    float x = m_orbitTarget.x + m_orbitDistance * cosf(m_orbitAngle);
    float z = m_orbitTarget.z + m_orbitDistance * sinf(m_orbitAngle);
    float y = m_orbitTarget.y + m_orbitHeight;
    
    m_position = glm::vec3(x, y, z);
    
    glm::vec3 upVec(0.0f, 1.0f, 0.0f);
    m_viewMatrix = glm::lookAt(m_position, m_orbitTarget, upVec);
    
    // Update forward vector
    m_forward = glm::normalize(m_orbitTarget - m_position);
}

void Camera::MoveForward(float delta)
{
    m_position += m_forward * delta;
    UpdateViewMatrix();
}

void Camera::MoveBackward(float delta)
{
    m_position -= m_forward * delta;
    UpdateViewMatrix();
}

void Camera::MoveLeft(float delta)
{
    m_position -= m_right * delta;
    UpdateViewMatrix();
}

void Camera::MoveRight(float delta)
{
    m_position += m_right * delta;
    UpdateViewMatrix();
}

void Camera::MoveUp(float delta)
{
    m_position += m_up * delta;
    UpdateViewMatrix();
}

void Camera::MoveDown(float delta)
{
    m_position -= m_up * delta;
    UpdateViewMatrix();
}

void Camera::RotateYaw(float delta)
{
    m_yaw += delta;
    
    glm::mat4 rotation = glm::rotate(glm::mat4(1.0f), m_yaw, glm::vec3(0.0f, 1.0f, 0.0f));
    glm::vec3 forwardBase(0.0f, 0.0f, 1.0f);
    glm::vec3 rightBase(1.0f, 0.0f, 0.0f);
    
    m_forward = glm::vec3(rotation * glm::vec4(forwardBase, 1.0f));
    m_right = glm::vec3(rotation * glm::vec4(rightBase, 1.0f));
    UpdateViewMatrix();
}

void Camera::RotatePitch(float delta)
{
    m_pitch += delta;
    m_pitch = std::max(-3.14159f / 2 + 0.1f, std::min(3.14159f / 2 - 0.1f, m_pitch));
    
    glm::mat4 rotation = glm::rotate(glm::mat4(1.0f), m_pitch, glm::vec3(1.0f, 0.0f, 0.0f));
    m_forward = glm::vec3(rotation * glm::vec4(m_forward, 0.0f));
    UpdateViewMatrix();
}
