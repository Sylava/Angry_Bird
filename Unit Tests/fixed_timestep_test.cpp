// Tests fixed physics step counts at different rendering frame rates.

#include "pch.h"

#include "fixed_timestep.h"
#include "cyclone/body.h"
#include "standard_projectile.h"

class FixedTimestepTest : public testing::Test
{
protected:
    void ConfigureBody(cyclone::RigidBody& _body)
    {
        _body.setPosition(0.0f, 50.0f, 0.0f);
        _body.setVelocity(10.0f, 0.0f, 0.0f);
        _body.setAcceleration(0.0f, -9.81f, 0.0f);
        _body.setDamping(1.0f, 1.0f);
        _body.setCanSleep(false);
        _body.setAwake(true);
        _body.calculateDerivedData();
    }

    int Simulate(cyclone::RigidBody& _body,
        int _frames, double _frame_dt)
    {
        siege_lab::FixedTimestep timestep;
        int step_count = 0;

        for (int i = 0; i < _frames; ++i)
        {
            timestep.Update(_frame_dt,
                [&_body, &step_count](float _dt)
                {
                    _body.integrate(_dt);
                    ++step_count;
                });
        }

        return step_count;
    }
};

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

TEST_F(FixedTimestepTest, PR05_IsIndependentOfRenderFPS)
{
    siege_lab::StandardProjectile first;
    siege_lab::StandardProjectile second;

    cyclone::RigidBody& body_a = first.GetBody();
    cyclone::RigidBody& body_b = second.GetBody();

    ConfigureBody(body_a);
    ConfigureBody(body_b);

    EXPECT_EQ(Simulate(body_a, 60, 1.0 / 30.0), 120);
    EXPECT_EQ(Simulate(body_b, 288, 1.0 / 144.0), 120);

    EXPECT_LE(
        (body_a.getPosition() - body_b.getPosition()).magnitude(),
        0.0001f);

    EXPECT_LE(
        (body_a.getVelocity() - body_b.getVelocity()).magnitude(),
        0.0001f);

    EXPECT_NEAR(body_a.getPosition().x, 20.0f, 0.0001f);
    EXPECT_NEAR(body_a.getVelocity().y, -19.62f, 0.0001f);
}