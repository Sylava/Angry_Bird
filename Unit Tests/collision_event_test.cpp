#include "pch.h"

#include "gtest/gtest.h"
#include "collision_event_generator.h"

namespace siege_lab
{

    ////////////////// FUNCTIONS ////////////////////////
     
    ContactSnapshot MakeGroundSnapshot(
        float _closing_speed,
        const cyclone::Vector3& _point)
    {
        ContactSnapshot snapshot{};
        snapshot.first = { 1, 1 };
        snapshot.second = kWorldGround;
        snapshot.point = _point;
        snapshot.normal = { 0.0f, 1.0f, 0.0f };
        snapshot.closing_speed = _closing_speed;

        return snapshot;
    }

    ContactSnapshot MakePairSnapshot(float _closing_speed)
    {
        ContactSnapshot snapshot{};
        snapshot.first = { 1, 1 };
        snapshot.second = { 2, 1 };
        snapshot.point = { 1.0f, 1.0f, 0.0f };
        snapshot.normal = { -1.0f, 0.0f, 0.0f };
        snapshot.closing_speed = _closing_speed;

        return snapshot;
    }
    
    
    ////////////////// TESTS ////////////////////////

    TEST(CollisionEvent, ContactProducesEnter)
    {
        CollisionEventGenerator generator;

        ContactSnapshot snapshot{};
        snapshot.first = { 1, 1 };
        snapshot.second = { 2, 1 };
        snapshot.point = { 1.0f, 1.0f, 0.0f };
        snapshot.normal = { -1.0f, 0.0f, 0.0f };
        snapshot.closing_speed = 4.0f;

        const auto events = generator.Generate(
            { snapshot }, 12, true);

        ASSERT_EQ(events.size(), 1u);

        const CollisionEvent& event = events[0];

        EXPECT_EQ(event.type, CollisionEventType::kEnter);
        EXPECT_EQ(event.first.slot, 1);
        EXPECT_EQ(event.first.generation, 1u);
        EXPECT_EQ(event.second.slot, 2);
        EXPECT_EQ(event.second.generation, 1u);
        EXPECT_NEAR(event.impact_speed, 4.0f, 0.001f);
        EXPECT_EQ(event.step_index, 12u);

        EXPECT_FLOAT_EQ(event.point.x, 1.0f);
        EXPECT_FLOAT_EQ(event.point.y, 1.0f);
        EXPECT_FLOAT_EQ(event.point.z, 0.0f);

        EXPECT_FLOAT_EQ(event.normal.x, -1.0f);
        EXPECT_FLOAT_EQ(event.normal.y, 0.0f);
        EXPECT_FLOAT_EQ(event.normal.z, 0.0f);
    }

    TEST(CollisionEvent, NoContactProducesNoEvent)
    {
        CollisionEventGenerator generator;

        for (std::uint64_t step = 1; step <= 10; ++step)
        {
            const auto events = generator.Generate({}, step, true);

            EXPECT_TRUE(events.empty());
        }
    }

    TEST(CollisionEvent, FourContactsGiveOnePair)
    {
        CollisionEventGenerator generator;

        const auto events = generator.Generate(
            {
                MakeGroundSnapshot(1.0f, { 0.0f, 1.0f, 0.0f }),
                MakeGroundSnapshot(2.0f, { 1.0f, 1.0f, 0.0f }),
                MakeGroundSnapshot(4.0f, { 2.0f, 1.0f, 0.0f }),
                MakeGroundSnapshot(3.0f, { 3.0f, 1.0f, 0.0f })
            }, 8, true);

        ASSERT_EQ(events.size(), 1u);

        const CollisionEvent& event = events[0];

        EXPECT_EQ(event.type, CollisionEventType::kEnter);
        EXPECT_FLOAT_EQ(event.impact_speed, 4.0f);
        EXPECT_FLOAT_EQ(event.point.x, 2.0f);
        EXPECT_FLOAT_EQ(event.point.y, 1.0f);
        EXPECT_FLOAT_EQ(event.point.z, 0.0f);
        EXPECT_EQ(event.step_index, 8u);
    }

    TEST(CollisionEvent, EnterThenExitOnly)
    {
        CollisionEventGenerator generator;

        const auto enter = generator.Generate(
            { MakePairSnapshot(4.0f) }, 1, true);

        ASSERT_EQ(enter.size(), 1u);
        EXPECT_EQ(enter[0].type, CollisionEventType::kEnter);
        EXPECT_EQ(enter[0].step_index, 1u);

        EXPECT_TRUE(generator.Generate(
            { MakePairSnapshot(0.05f) }, 2, true).empty());

        EXPECT_TRUE(generator.Generate(
            { MakePairSnapshot(0.05f) }, 3, true).empty());

        const auto exit = generator.Generate(
            { MakePairSnapshot(0.05f) }, 4, true);

        ASSERT_EQ(exit.size(), 1u);
        EXPECT_EQ(exit[0].type, CollisionEventType::kExit);
        EXPECT_EQ(exit[0].step_index, 4u);

        EXPECT_TRUE(generator.Generate({}, 5, true).empty());
        EXPECT_TRUE(generator.Generate({}, 6, true).empty());
    }

    TEST(CollisionEvent, PairOrderingIsStable)
    {
        CollisionEventGenerator generator;

        ContactSnapshot first = MakePairSnapshot(4.0f);
        ContactSnapshot second = first;

        second.first = first.second;
        second.second = first.first;
        second.normal = first.normal * -1.0f;

        const auto enter = generator.Generate({ first }, 1, true);

        ASSERT_EQ(enter.size(), 1u);
        EXPECT_EQ(enter[0].type, CollisionEventType::kEnter);
        EXPECT_EQ(enter[0].step_index, 1u);

        const auto events = generator.Generate({ second }, 2, true);

        EXPECT_TRUE(events.empty());
    }

}  // namespace siege_lab