// Implements free camera movement and rotation.

#include "free_camera.h"

#include <algorithm>
#include <cmath>

#include "raymath.h"

namespace siege_lab
{
    FreeCamera::FreeCamera(
        Vector3 _position, float _yaw, float _pitch)
        : m_position(_position),
        m_yaw(_yaw),
        m_pitch(std::clamp(_pitch, -89.0f, 89.0f))
    {
    }

    Vector3 FreeCamera::GetDirection() const
    {
        float yaw = m_yaw * DEG2RAD;
        float pitch = m_pitch * DEG2RAD;

        return {
            std::cos(pitch) * std::cos(yaw),
            std::sin(pitch),
            std::cos(pitch) * std::sin(yaw)
        };
    }

    Camera3D FreeCamera::GetCamera() const
    {
        Camera3D camera{};
        camera.position = m_position;
        camera.target = Vector3Add(m_position, GetDirection());
        camera.up = { 0.0f, 1.0f, 0.0f };
        camera.fovy = 45.0f;
        camera.projection = CAMERA_PERSPECTIVE;

        return camera;
    }

    void FreeCamera::Rotate(const InputSnapshot& _input)
    {
        if (!_input.right_mouse_down)
        {
            return;
        }

        m_yaw += _input.mouse_delta_x * kMouseSensitivity;
        m_pitch -= _input.mouse_delta_y * kMouseSensitivity;
        m_pitch = std::clamp(m_pitch, -89.0f, 89.0f);
    }

    void FreeCamera::Move(
        const InputSnapshot& _input, float _dt)
    {
        Vector3 forward = GetDirection();
        Vector3 right = Vector3Normalize(
            Vector3CrossProduct(forward, { 0, 1, 0 }));

        Vector3 movement = Vector3Add(
            Vector3Scale(forward, _input.camera_pitch),
            Vector3Scale(right, _input.camera_yaw));

        movement.y += _input.camera_vertical;

        if (Vector3Length(movement) > 1.0f)
        {
            movement = Vector3Normalize(movement);
        }

        m_position = Vector3Add(m_position,
            Vector3Scale(movement, kMoveSpeed * _dt));
    }

    void FreeCamera::Update(
        const InputSnapshot& _input, float _dt)
    {
        Rotate(_input);
        Move(_input, _dt);
    }
}