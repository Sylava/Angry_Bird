// Declares a freely movable camera.

#ifndef SIEGE_LAB_FREE_CAMERA_H_
#define SIEGE_LAB_FREE_CAMERA_H_

#include "raylib.h"

#include "i_camera_controller.h"
#include "input_snapshot.h"

namespace siege_lab
{
    class FreeCamera : public ICameraController
    {
    private:
        Vector3 m_position;
        float m_yaw;
        float m_pitch;

        static constexpr float kMoveSpeed = 8.0f;
        static constexpr float kMouseSensitivity = 0.25f;

        Vector3 GetDirection() const;
        void Rotate(const InputSnapshot& _input);
        void Move(const InputSnapshot& _input, float _dt);

    public:
        FreeCamera(Vector3 _position, float _yaw, float _pitch);

        Camera3D GetCamera() const override;

        void Update(const InputSnapshot& _input, float _dt) override;
    };
}

#endif  // SIEGE_LAB_FREE_CAMERA_H_