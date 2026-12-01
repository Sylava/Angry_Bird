#include "pch.h"

#include "pillar_block.h"

TEST(PillarBlock, ConfiguresMass)
{
    siege_lab::PillarBlock pillar;

    EXPECT_NEAR(pillar.GetBody().getInverseMass(),
        1.0f / 3.0f, 0.0001f);
}

TEST(PillarBlock, ConfiguresDimensions)
{
    siege_lab::PillarBlock pillar;

    cyclone::Vector3 half_size = pillar.GetBox().halfSize;

    EXPECT_NEAR(half_size.x, 0.5f, 0.0001f);
    EXPECT_NEAR(half_size.y, 1.5f, 0.0001f);
    EXPECT_NEAR(half_size.z, 0.5f, 0.0001f);
}