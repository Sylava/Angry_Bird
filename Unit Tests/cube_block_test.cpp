#include "pch.h"

#include "cube_block.h"

TEST(CubeBlock, ConfiguresMass)
{
    siege_lab::CubeBlock cube;

    EXPECT_NEAR(cube.GetBody().getInverseMass(),
        1.0f / 1.5f, 0.0001f);
}

TEST(CubeBlock, ConfiguresDimensions)
{
    siege_lab::CubeBlock cube;

    cyclone::Vector3 half_size = cube.GetBox().halfSize;

    EXPECT_NEAR(half_size.x, 0.5f, 0.0001f);
    EXPECT_NEAR(half_size.y, 0.5f, 0.0001f);
    EXPECT_NEAR(half_size.z, 0.5f, 0.0001f);
}