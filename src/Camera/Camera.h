#pragma once
#include <glm/glm.hpp>

enum class CameraMode
{
    FreeFly,
    Orbit
};

class Camera
{
public:
    Camera();
    ~Camera();

    void Update(float deltaTime);
    
    glm::mat4 GetViewMatrix() const;
    glm::mat4 GetProjectionMatrix() const;
    glm::vec3 GetPosition() const { return m_position; }
    glm::vec3 GetForward() const { return m_forward; }

    void SetPosition(const glm::vec3& pos) { m_position = pos; }
    void SetLookAt(const glm::vec3& target);
    void SetProjection(float fov, float aspect, float nearZ, float farZ);
    
    void SetMode(CameraMode mode) { m_mode = mode; }
    CameraMode GetMode() const { return m_mode; }
    
    void SetOrbitTarget(const glm::vec3& target) { m_orbitTarget = target; }
    void SetOrbitDistance(float distance) { m_orbitDistance = distance; }
    void SetOrbitSpeed(float speed) { m_orbitSpeed = speed; }

    // Input handling
    void MoveForward(float delta);
    void MoveBackward(float delta);
    void MoveLeft(float delta);
    void MoveRight(float delta);
    void MoveUp(float delta);
    void MoveDown(float delta);
    void RotateYaw(float delta);
    void RotatePitch(float delta);

private:
    void UpdateViewMatrix();
    void UpdateFreeFly(float deltaTime);
    void UpdateOrbit(float deltaTime);

    glm::vec3 m_position;
    glm::vec3 m_forward;
    glm::vec3 m_right;
    glm::vec3 m_up;
    
    glm::mat4 m_viewMatrix;
    glm::mat4 m_projectionMatrix;
    
    float m_yaw;
    float m_pitch;
    
    CameraMode m_mode;
    glm::vec3 m_orbitTarget;
    float m_orbitDistance;
    float m_orbitAngle;
    float m_orbitSpeed;
    float m_orbitHeight;
};
