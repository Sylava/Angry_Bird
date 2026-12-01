#include "pch.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "cyclone/body.h"
#include "cyclone/collide_fine.h"
#include "game_entity.h"
#include "level_builder.h"
#include "physics_world.h"
#include "scene_objects.h"
#include "cube_block.h"
#include "pillar_block.h"
#include "entity_id.h"
#include "standard_projectile.h"


namespace
{
    float GetHorizontalDisplacement(
        const cyclone::Vector3& _position)
    {
        return static_cast<float>(std::sqrt(
            _position.x * _position.x +
            _position.z * _position.z));
    }

    float GetTilt(cyclone::RigidBody& _body)
    {
        cyclone::Vector3 up =
            _body.getDirectionInWorldSpace(
                cyclone::Vector3(0.0f, 1.0f, 0.0f));

        float cosine = std::clamp(
            static_cast<float>(up.y), -1.0f, 1.0f);

        return std::acos(cosine) *
            (180.0f / std::numbers::pi_v<float>);
    }

    void RegisterGround(siege_lab::PhysicsWorld& _world)
    {
        cyclone::CollisionPlane ground;
        ground.direction =
            cyclone::Vector3(0.0f, 1.0f, 0.0f);
        ground.offset = 0.0f;

        _world.RegisterPlane(ground);
    }

    void CheckTowerPose(cyclone::RigidBody& _pillar,
        cyclone::RigidBody& _cube)
    {
        cyclone::Vector3 pillar_position = _pillar.getPosition();
        cyclone::Vector3 cube_position = _cube.getPosition();

        EXPECT_GT(cube_position.y, pillar_position.y);

        EXPECT_LE(GetHorizontalDisplacement(pillar_position), 0.15f);
        EXPECT_LE(GetHorizontalDisplacement(cube_position), 0.15f);

        EXPECT_NEAR(pillar_position.y, 1.5f, 0.10f);
        EXPECT_NEAR(cube_position.y, 3.5f, 0.10f);

        EXPECT_LE(GetTilt(_pillar), 5.0f);
    }
    template<std::size_t Capacity>
    void CreateTestProjectile(siege_lab::SceneObjects<Capacity>& _scene,
        siege_lab::PhysicsWorld& _world)
    {
        siege_lab::EntityId id =
            _scene.template CreateEntity<siege_lab::StandardProjectile>();

        auto* projectile = _scene.Get(id);
        ASSERT_NE(projectile, nullptr);

        cyclone::RigidBody& body = projectile->GetBody();

        body.setPosition(-8.0f, 1.1f, 0.0f);
        body.setVelocity(16.0f, 1.5f, 0.0f);
        body.calculateDerivedData();

        projectile->RegisterPhysics(_world, id);
    }
}

TEST(Tower, RemainsStandingAtRest)
{
    siege_lab::SceneObjects<4> scene;
    siege_lab::PhysicsWorld world;
    siege_lab::LevelBuilder builder;

    RegisterGround(world);

    siege_lab::LevelEntities entities =
        builder.BuildPillarCube(scene, world);

    auto* pillar = scene.Get(entities.pillar_id);
    auto* cube = scene.Get(entities.cube_id);

    ASSERT_NE(pillar, nullptr);
    ASSERT_NE(cube, nullptr);

    bool contact_detected = false;

    for (int i = 0; i < 780; ++i)
    {
        world.Step(1.0f / 60.0f);
        contact_detected |= world.GetContactCount() > 0;
        CheckTowerPose(pillar->GetBody(), cube->GetBody());
    }

    EXPECT_TRUE(contact_detected);
}

TEST(Tower, BoxesCollideWithEachOther)
{
    siege_lab::SceneObjects<4> scene;
    siege_lab::PhysicsWorld world;
    siege_lab::LevelBuilder builder;

    RegisterGround(world);

    siege_lab::LevelEntities entities =
        builder.BuildPillarCube(scene, world);

    auto* pillar = static_cast<siege_lab::PillarBlock*>(
        scene.Get(entities.pillar_id));

    auto* cube = static_cast<siege_lab::CubeBlock*>(
        scene.Get(entities.cube_id));

    ASSERT_NE(pillar, nullptr);
    ASSERT_NE(cube, nullptr);

    cube->SetPosition({ 0.0f, 4.5f, 0.0f });
    cube->GetBody().setVelocity(0.0f, -2.0f, 0.0f);

    for (int i = 0; i < 120; ++i)
    {
        world.Step(1.0f / 60.0f);

        cyclone::Vector3 pillar_position =
            pillar->GetBody().getPosition();

        cyclone::Vector3 cube_position =
            cube->GetBody().getPosition();

        EXPECT_GE(cube_position.y - pillar_position.y, 1.8f);
    }

    EXPECT_NEAR(cube->GetBody().getPosition().y, 3.5f, 0.10f);
}

TEST(Tower, OffCenterHitProducesRotation)
{
    siege_lab::SceneObjects<4> scene;
    siege_lab::PhysicsWorld world;
    siege_lab::LevelBuilder builder;

    RegisterGround(world);

    siege_lab::LevelEntities entities =
        builder.BuildPillarCube(scene, world);

    auto* pillar = scene.Get(entities.pillar_id);
    auto* cube = scene.Get(entities.cube_id);

    ASSERT_NE(pillar, nullptr);
    ASSERT_NE(cube, nullptr);

    CreateTestProjectile(scene, world);
    ASSERT_EQ(world.GetRegistrationCount(), 3u);

    float max_tilt = 0.0f;
    bool cube_fell = false;

    for (int i = 0; i < 600; ++i)
    {
        world.Step(1.0f / 60.0f);

        max_tilt = std::max(max_tilt, GetTilt(pillar->GetBody()));

        if (cube->GetBody().getPosition().y <= 1.0f)
        {
            cube_fell = true;
        }
    }

    EXPECT_GE(max_tilt, 15.0f);
    EXPECT_TRUE(cube_fell);
}