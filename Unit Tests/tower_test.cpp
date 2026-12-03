#include "pch.h"

#include <algorithm>
#include <cmath>
#include <numbers>

#include "cyclone/body.h"
#include "cyclone/collide_fine.h"

#include "contact_snapshot.h"
#include "cube_block.h"
#include "entity_id.h"
#include "game_entity.h"
#include "level_builder.h"
#include "physics_world.h"
#include "pillar_block.h"
#include "scene_objects.h"
#include "standard_projectile.h"

class Tower : public testing::Test
{
protected:
    siege_lab::SceneObjects<4> m_scene;
    siege_lab::PhysicsWorld m_world;

    siege_lab::PillarBlock* m_pillar = nullptr;
    siege_lab::CubeBlock* m_cube = nullptr;

    siege_lab::LevelEntities m_level_entities{};

    siege_lab::EntityId m_projectile_id{};

    static constexpr float kFixedDt = 1.0f / 60.0f;

    void SetUp() override
    {
        RegisterGround();

        siege_lab::LevelBuilder builder;

        m_level_entities =
            builder.BuildPillarCube(m_scene, m_world);

        m_pillar = static_cast<siege_lab::PillarBlock*>(
            m_scene.Get(m_level_entities.pillar_id));

        m_cube = static_cast<siege_lab::CubeBlock*>(
            m_scene.Get(m_level_entities.cube_id));

        ASSERT_NE(m_pillar, nullptr);
        ASSERT_NE(m_cube, nullptr);
    }

    void TearDown() override
    {
        m_world.Reset();
    }

    void RegisterGround()
    {
        cyclone::CollisionPlane ground;
        ground.direction =
            cyclone::Vector3(0.0f, 1.0f, 0.0f);
        ground.offset = 0.0f;

        m_world.RegisterPlane(ground);
    }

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

    void CheckTowerPose()
    {
        cyclone::Vector3 pillar_position =
            m_pillar->GetBody().getPosition();

        cyclone::Vector3 cube_position =
            m_cube->GetBody().getPosition();

        EXPECT_GT(cube_position.y, pillar_position.y);

        EXPECT_LE(
            GetHorizontalDisplacement(pillar_position), 0.15f);
        EXPECT_LE(
            GetHorizontalDisplacement(cube_position), 0.15f);

        EXPECT_NEAR(pillar_position.y, 1.5f, 0.10f);
        EXPECT_NEAR(cube_position.y, 3.5f, 0.10f);

        EXPECT_LE(GetTilt(m_pillar->GetBody()), 5.0f);
    }

    void CreateTestProjectile()
    {
        m_projectile_id =
            m_scene.CreateEntity<siege_lab::StandardProjectile>();

        auto* projectile = m_scene.Get(m_projectile_id);
        ASSERT_NE(projectile, nullptr);

        cyclone::RigidBody& body = projectile->GetBody();

        body.setPosition(-8.0f, 1.1f, 0.0f);
        body.setVelocity(16.0f, 1.5f, 0.0f);
        body.calculateDerivedData();

        projectile->RegisterPhysics(m_world, m_projectile_id);
    }

    bool IsSameEntity(siege_lab::EntityId _first,
        siege_lab::EntityId _second) const
    {
        return _first.slot == _second.slot &&
            _first.generation == _second.generation;
    }

    bool HasContact(siege_lab::EntityId _first,
        siege_lab::EntityId _second) const
    {
        for (const auto& snapshot : m_world.GetContactSnapshots())
        {
            bool direct =
                IsSameEntity(snapshot.first, _first) &&
                IsSameEntity(snapshot.second, _second);

            bool reversed =
                IsSameEntity(snapshot.first, _second) &&
                IsSameEntity(snapshot.second, _first);

            if (direct || reversed)
            {
                return true;
            }
        }

        return false;
    }

    void CheckBoxSeparation()
    {
        cyclone::Vector3 pillar_position =
            m_pillar->GetBody().getPosition();

        cyclone::Vector3 cube_position =
            m_cube->GetBody().getPosition();

        EXPECT_GE(cube_position.y - pillar_position.y, 1.8f);
    }

    bool HasCubeFallen()
    {
        return m_cube->GetBody().getPosition().y <= 1.0f;
    }
};

TEST_F(Tower, RemainsStandingAtRest)
{
    bool ground_contact = false;
    bool box_contact = false;

    for (int i = 0; i < 780; ++i)
    {
        m_world.Step(kFixedDt);

        ground_contact |= HasContact(
            m_level_entities.pillar_id,
            siege_lab::kWorldGround);

        box_contact |= HasContact(
            m_level_entities.pillar_id,
            m_level_entities.cube_id);

        CheckTowerPose();
    }

    EXPECT_TRUE(ground_contact);
    EXPECT_TRUE(box_contact);
}

TEST_F(Tower, BoxesCollideWithEachOther)
{
    m_cube->SetPosition({ 0.0f, 4.5f, 0.0f });
    m_cube->GetBody().setVelocity(0.0f, -2.0f, 0.0f);

    bool box_contact = false;

    for (int i = 0; i < 120; ++i)
    {
        m_world.Step(kFixedDt);

        box_contact |= HasContact(
            m_level_entities.pillar_id,
            m_level_entities.cube_id);

        CheckBoxSeparation();
    }

    EXPECT_TRUE(box_contact);

    EXPECT_NEAR(
        m_cube->GetBody().getPosition().y, 3.5f, 0.10f);
}

TEST_F(Tower, OffCenterHitProducesRotation)
{
    ASSERT_NO_FATAL_FAILURE(CreateTestProjectile());
    ASSERT_EQ(m_world.GetRegistrationCount(), 3u);

    float max_tilt = 0.0f;
    bool cube_fell = false;
    bool projectile_contact = false;

    for (int i = 0; i < 600; ++i)
    {
        m_world.Step(kFixedDt);

        projectile_contact |= HasContact(
            m_projectile_id,
            m_level_entities.pillar_id);

        max_tilt = std::max(
            max_tilt, GetTilt(m_pillar->GetBody()));

        if (m_cube->GetBody().getPosition().y <= 1.0f)
        {
            cube_fell = true;
        }
    }

    EXPECT_TRUE(projectile_contact);
    EXPECT_GE(max_tilt, 15.0f);
    EXPECT_TRUE(cube_fell);
}