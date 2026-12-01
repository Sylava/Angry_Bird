#include "pch.h"

#include "launcher.h"
#include "shot_controller.h"

TEST(Projectile, PR01_OnlyOneShotPerKeyPress)
{
    siege_lab::SceneObjects<16> scene;
    siege_lab::ShotController controller(5);

    siege_lab::Launcher launcher(
        { -8.0f, 1.0f, 0.0f }, 0.0f, 30.0f, 16.0f);

    siege_lab::InputSnapshot input{};

    for (int i = 0; i < 10; ++i)
    {
        input.fire_pressed = (i == 0);

        controller.Update(
            input, launcher.GetShotSettings(), scene);
    }

    EXPECT_EQ(scene.GetCount(), 1u);
    EXPECT_EQ(controller.GetAmmo(), 4);
}

TEST(ShotController, CannotFireWithoutAmmo)
{
    siege_lab::SceneObjects<4> scene;
    siege_lab::ShotController controller(0);

    siege_lab::Launcher launcher(
        { -8.0f, 1.0f, 0.0f }, 0.0f, 30.0f, 16.0f);

    siege_lab::InputSnapshot input{};
    input.fire_pressed = true;

    siege_lab::EntityId id = controller.Update(
        input, launcher.GetShotSettings(), scene);

    EXPECT_EQ(id.slot, -1);

    EXPECT_EQ(scene.GetCount(), 0u);
    EXPECT_EQ(controller.GetAmmo(), 0);
}

TEST(ShotController, FullPoolDoesNotConsumeAmmo)
{
    siege_lab::SceneObjects<1> scene;
    siege_lab::ShotController controller(5);

    siege_lab::Launcher launcher(
        { -8.0f, 1.0f, 0.0f }, 0.0f, 30.0f, 16.0f);

    siege_lab::InputSnapshot input{};
    input.fire_pressed = true;

    siege_lab::EntityId first = controller.Update(
        input, launcher.GetShotSettings(), scene);

    siege_lab::EntityId second = controller.Update(
        input, launcher.GetShotSettings(), scene);

    EXPECT_GE(first.slot, 0);
    EXPECT_EQ(second.slot, -1);

    EXPECT_EQ(scene.GetCount(), 1u);
    EXPECT_EQ(controller.GetAmmo(), 4);
}

TEST(ShotController, NewPressCreatesAnotherProjectile)
{
    siege_lab::SceneObjects<4> scene;
    siege_lab::ShotController controller(5);

    siege_lab::Launcher launcher(
        { -8.0f, 1.0f, 0.0f }, 0.0f, 30.0f, 16.0f);

    siege_lab::InputSnapshot input{};
    input.fire_pressed = true;
    controller.Update(input, launcher.GetShotSettings(), scene);

    input.fire_pressed = false;

    siege_lab::EntityId id = controller.Update(
        input, launcher.GetShotSettings(), scene);

    EXPECT_EQ(id.slot, -1);

    input.fire_pressed = true;
    controller.Update(input, launcher.GetShotSettings(), scene);

    EXPECT_EQ(scene.GetCount(), 2u);
    EXPECT_EQ(controller.GetAmmo(), 3);
}

TEST(ShotController, ReturnsCreatedProjectileId)
{
    siege_lab::SceneObjects<4> scene;
    siege_lab::ShotController controller(5);

    siege_lab::Launcher launcher(
        { -8.0f, 1.0f, 0.0f }, 0.0f, 30.0f, 16.0f);

    siege_lab::InputSnapshot input{};
    input.fire_pressed = true;

    siege_lab::EntityId id = controller.Update(
        input, launcher.GetShotSettings(), scene);

    EXPECT_GE(id.slot, 0);
    EXPECT_NE(scene.Get(id), nullptr);
}