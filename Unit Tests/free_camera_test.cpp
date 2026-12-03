#include "pch.h"

#include "camera_manager.h"
#include "free_camera.h"
#include "input_snapshot.h"
#include "orbit_camera.h"

TEST(FreeCamera, MovesForward)
{
    siege_lab::FreeCamera camera({ 0, 0, 0 }, 0, 0);
    siege_lab::InputSnapshot input{};

    input.camera_pitch = 1.0f;
    camera.Update(input, 1.0f);

    Camera3D result = camera.GetCamera();

    EXPECT_NEAR(result.position.x, 8.0f, 0.0001f);
    EXPECT_NEAR(result.position.y, 0.0f, 0.0001f);
    EXPECT_NEAR(result.position.z, 0.0f, 0.0001f);
}

TEST(FreeCamera, MovesVertically)
{
    siege_lab::FreeCamera camera({ 0, 0, 0 }, 0, 0);
    siege_lab::InputSnapshot input{};

    input.camera_vertical = 1.0f;
    camera.Update(input, 1.0f);

    EXPECT_NEAR(camera.GetCamera().position.y,
        8.0f, 0.0001f);
}

TEST(FreeCamera, RotatesWithMouse)
{
    siege_lab::FreeCamera camera({ 0, 0, 0 }, 0, 0);
    siege_lab::InputSnapshot input{};

    input.right_mouse_down = true;
    input.mouse_delta_x = 360.0f;

    camera.Update(input, 0.0f);

    Camera3D result = camera.GetCamera();

    EXPECT_NEAR(result.target.x, 0.0f, 0.0001f);
    EXPECT_NEAR(result.target.z, 1.0f, 0.0001f);
}

TEST(CameraManager, SwitchesBetweenControllers)
{
    siege_lab::OrbitCamera orbit({ 0, 0, 0 }, 0, 30, 10);
    siege_lab::FreeCamera free_camera({ 20, 5, 0 }, 0, 0);
    siege_lab::CameraManager manager;

    manager.SetController(&orbit);
    EXPECT_FLOAT_EQ(manager.GetCamera().position.x,
        orbit.GetCamera().position.x);

    manager.SetController(&free_camera);
    EXPECT_FLOAT_EQ(manager.GetCamera().position.x, 20.0f);

    manager.SetController(&orbit);
    EXPECT_FLOAT_EQ(manager.GetCamera().position.x,
        orbit.GetCamera().position.x);
}