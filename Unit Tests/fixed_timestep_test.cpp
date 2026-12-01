// Tests fixed physics step counts at different rendering frame rates.

#include "pch.h"

#include "fixed_timestep.h"

TEST(FixedTimestep, Executes120StepsAt30FPS)
{
    siege_lab::FixedTimestep timestep;

    int step_count = 0;

    for (int i = 0; i < 60; ++i)
    {
        timestep.Update(
            1.0 / 30.0,
            [&step_count](float)
            {
                ++step_count;
            });
    }

    EXPECT_EQ(step_count, 120);
}

TEST(FixedTimestep, Executes120StepsAt144FPS)
{
    siege_lab::FixedTimestep timestep;

    int step_count = 0;

    for (int i = 0; i < 288; ++i)
    {
        timestep.Update(
            1.0 / 144.0,
            [&step_count](float)
            {
                ++step_count;
            });
    }

    EXPECT_EQ(step_count, 120);
}