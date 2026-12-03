#include "pch.h"

#include "block.h"
#include "entity_id.h"
#include "physics_world.h"
#include "pillar_block.h"
#include "trajectory_obstacle.h"


namespace
{
    class TestBlock : public siege_lab::Block
    {
    protected:
        Color GetColor() const override
        {
            return BROWN;
        }
    public:
        TestBlock() = default;

        TestBlock(float _mass, Vector3 _size)
        {
            ConfigurePhysics(_mass, _size);
        }

        explicit TestBlock(bool _dirty_state)
        {
            if (_dirty_state)
            {
                GetBody().setPosition(5.0f, 4.0f, 3.0f);
                GetBody().setVelocity(1.0f, 2.0f, 3.0f);
                GetBody().setRotation(1.0f, 2.0f, 3.0f);
                GetBody().setOrientation(0.0f, 1.0f, 0.0f, 0.0f);
                GetBody().setCanSleep(false);
            }

            ConfigurePhysics(3.0f, { 1.0f, 3.0f, 1.0f });
        }

        void Draw() override
        {
        }
    };
}

TEST(Block, ColliderIsLinkedToOwnBody)
{
    TestBlock block;

    EXPECT_EQ(block.GetBox().body, &block.GetBody());
}

TEST(Block, ConfiguresMass)
{
    TestBlock block(3.0f, { 1.0f, 3.0f, 1.0f });

    EXPECT_NEAR(block.GetBody().getInverseMass(),
        1.0f / 3.0f, 0.0001f);
}

TEST(Block, ConfiguresHalfSize)
{
    TestBlock block(3.0f, { 1.0f, 3.0f, 1.0f });

    cyclone::Vector3 half_size = block.GetBox().halfSize;

    EXPECT_NEAR(half_size.x, 0.5f, 0.0001f);
    EXPECT_NEAR(half_size.y, 1.5f, 0.0001f);
    EXPECT_NEAR(half_size.z, 0.5f, 0.0001f);
}

TEST(Block, ConfiguresInertiaTensor)
{
    TestBlock block(3.0f, { 1.0f, 3.0f, 1.0f });

    cyclone::Matrix3 tensor =
        block.GetBody().getInverseInertiaTensor();

    EXPECT_NEAR(tensor.data[0], 0.4f, 0.0001f);
    EXPECT_NEAR(tensor.data[4], 2.0f, 0.0001f);
    EXPECT_NEAR(tensor.data[8], 0.4f, 0.0001f);
}

TEST(Block, ConfiguresGravity)
{
    TestBlock block(3.0f, { 1.0f, 3.0f, 1.0f });

    cyclone::Vector3 acceleration =
        block.GetBody().getAcceleration();

    EXPECT_NEAR(acceleration.x, 0.0f, 0.0001f);
    EXPECT_NEAR(acceleration.y, -9.81f, 0.0001f);
    EXPECT_NEAR(acceleration.z, 0.0f, 0.0001f);
}

TEST(Block, ConfiguresDamping)
{
    TestBlock block(3.0f, { 1.0f, 3.0f, 1.0f });

    EXPECT_NEAR(block.GetBody().getLinearDamping(),
        0.98f, 0.0001f);

    EXPECT_NEAR(block.GetBody().getAngularDamping(),
        0.85f, 0.0001f);
}

TEST(Block, InitializesBodyState)
{
    TestBlock block(true);

    cyclone::RigidBody& body = block.GetBody();

    EXPECT_NEAR(body.getPosition().magnitude(), 0.0f, 0.0001f);
    EXPECT_NEAR(body.getVelocity().magnitude(), 0.0f, 0.0001f);
    EXPECT_NEAR(body.getRotation().magnitude(), 0.0f, 0.0001f);
}

TEST(Block, InitializesOrientation)
{
    TestBlock block(true);

    cyclone::Quaternion orientation =
        block.GetBody().getOrientation();

    EXPECT_NEAR(orientation.r, 1.0f, 0.0001f);
    EXPECT_NEAR(orientation.i, 0.0f, 0.0001f);
    EXPECT_NEAR(orientation.j, 0.0f, 0.0001f);
    EXPECT_NEAR(orientation.k, 0.0f, 0.0001f);
}

TEST(Block, AllowsSleeping)
{
    TestBlock block(true);

    EXPECT_TRUE(block.GetBody().getCanSleep());
}

TEST(Block, RegistersInPhysicsWorld)
{
    TestBlock block(3.0f, { 1.0f, 3.0f, 1.0f });

    siege_lab::PhysicsWorld world;
    siege_lab::EntityId id{ 0, 1 };

    block.RegisterPhysics(world, id);

    EXPECT_EQ(world.GetRegistrationCount(), 1u);
}

TEST(Block, SetsBodyPosition)
{
    TestBlock block(3.0f, { 1.0f, 3.0f, 1.0f });

    block.SetPosition({ 0.0f, 1.5f, 0.0f });

    cyclone::Vector3 position = block.GetBody().getPosition();

    EXPECT_NEAR(position.x, 0.0f, 0.0001f);
    EXPECT_NEAR(position.y, 1.5f, 0.0001f);
    EXPECT_NEAR(position.z, 0.0f, 0.0001f);
}

TEST(Block, UpdatesColliderPosition)
{
    TestBlock block(3.0f, { 1.0f, 3.0f, 1.0f });

    block.SetPosition({ 0.0f, 1.5f, 0.0f });

    cyclone::Vector3 position = block.GetBox().getAxis(3);

    EXPECT_NEAR(position.x, 0.0f, 0.0001f);
    EXPECT_NEAR(position.y, 1.5f, 0.0001f);
    EXPECT_NEAR(position.z, 0.0f, 0.0001f);
}

TEST(Block, CreatesTrajectoryObstacle)
{
    siege_lab::PillarBlock pillar;
    pillar.SetPosition({ 2.0f, 1.5f, 3.0f });

    siege_lab::TrajectoryObstacle obstacle =
        pillar.GetTrajectoryObstacle();

    EXPECT_NEAR(obstacle.position.x, 2.0f, 0.0001f);
    EXPECT_NEAR(obstacle.position.y, 1.5f, 0.0001f);
    EXPECT_NEAR(obstacle.position.z, 3.0f, 0.0001f);

    EXPECT_NEAR(obstacle.half_size.x, 0.5f, 0.0001f);
    EXPECT_NEAR(obstacle.half_size.y, 1.5f, 0.0001f);
    EXPECT_NEAR(obstacle.half_size.z, 0.5f, 0.0001f);
}

TEST(Block, TrajectoryObstacleUsesBodyOrientation)
{
    siege_lab::PillarBlock pillar;

    pillar.GetBody().setOrientation(
        0.70710678f, 0.0f, 0.0f, 0.70710678f);

    pillar.GetBody().calculateDerivedData();
    pillar.GetBox().calculateInternals();

    siege_lab::TrajectoryObstacle obstacle =
        pillar.GetTrajectoryObstacle();

    EXPECT_NEAR(obstacle.orientation.x, 0.0f, 0.0001f);
    EXPECT_NEAR(obstacle.orientation.y, 0.0f, 0.0001f);
    EXPECT_NEAR(obstacle.orientation.z, 0.70710678f, 0.0001f);
    EXPECT_NEAR(obstacle.orientation.w, 0.70710678f, 0.0001f);
}