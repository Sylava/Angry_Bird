#include "pch.h"

#include "block.h"

namespace
{
    class TestBlock : public siege_lab::Block
    {
    public:
        TestBlock() = default;

        TestBlock(float _mass, Vector3 _size)
        {
            ConfigurePhysics(_mass, _size);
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