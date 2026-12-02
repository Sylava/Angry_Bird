#include <utility>

#include "pch.h"
#include "gtest/gtest.h"
#include "collision_event_generator.h"
#include "collision_event_dispatcher.h"

namespace siege_lab
{
    class CountingCollisionListener : public ICollisionListener
    {
    public:
        int count = 0;

        void OnCollision(const CollisionEvent&) override
        {
            ++count;
        }
    };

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

    std::vector<ContactSnapshot> MakeRestingStackSnapshots()
    {
        std::vector<ContactSnapshot> snapshots;

        for (int i = 1; i <= 4; ++i)
        {
            ContactSnapshot snapshot = MakePairSnapshot(0.05f);

            snapshot.first = { i, 1 };
            snapshot.second = { i + 1, 1 };

            snapshots.push_back(snapshot);
        }

        return snapshots;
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
            EXPECT_EQ(generator.GetActivePairCount(), 0u);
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

        const ContactSnapshot ab = MakePairSnapshot(4.0f);

        ContactSnapshot ba = ab;
        std::swap(ba.first, ba.second);
        ba.normal *= -1.0f;

        const auto events = generator.Generate({ ab }, 1, true);

        ASSERT_EQ(events.size(), 1u);
        EXPECT_EQ(events[0].type, CollisionEventType::kEnter);
        EXPECT_EQ(events[0].step_index, 1u);

        EXPECT_EQ(events[0].first.slot, 1);
        EXPECT_EQ(events[0].first.generation, 1u);
        EXPECT_EQ(events[0].second.slot, 2);
        EXPECT_EQ(events[0].second.generation, 1u);

        EXPECT_EQ(generator.GetActivePairCount(), 1u);

        EXPECT_TRUE(generator.Generate({ ba }, 2, true).empty());

        EXPECT_EQ(generator.GetActivePairCount(), 1u);
    }

    TEST(CollisionEvent, ResetInvalidatesPreviousPairs)
    {
        CollisionEventGenerator generator;
        ContactSnapshot snapshot = MakePairSnapshot(4.0f);

        const auto previous = generator.Generate({ snapshot }, 1, true);

        ASSERT_EQ(previous.size(), 1u);
        EXPECT_EQ(previous[0].type, CollisionEventType::kEnter);
        EXPECT_EQ(generator.GetActivePairCount(), 1u);

        generator.Reset();
        EXPECT_EQ(generator.GetActivePairCount(), 0u);

        snapshot.first.generation = 2;
        snapshot.second.generation = 2;

        const auto current = generator.Generate({ snapshot }, 1, true);

        ASSERT_EQ(current.size(), 1u);
        EXPECT_EQ(current[0].type, CollisionEventType::kEnter);
        EXPECT_EQ(current[0].first.slot, 1);
        EXPECT_EQ(current[0].first.generation, 2u);
        EXPECT_EQ(current[0].second.slot, 2);
        EXPECT_EQ(current[0].second.generation, 2u);
        EXPECT_EQ(current[0].step_index, 1u);
        EXPECT_EQ(generator.GetActivePairCount(), 1u);
        EXPECT_TRUE(generator.Generate({}, 2, true).empty());
    }

    TEST(CollisionEvent, DispatcherNotifiesSubscribers)
    {
        CountingCollisionListener first;
        CountingCollisionListener second;
        CollisionEventDispatcher dispatcher;

        dispatcher.Subscribe(first);
        const auto token = dispatcher.Subscribe(second);

        CollisionEvent event{};
        event.type = CollisionEventType::kEnter;

        dispatcher.Publish(event);

        EXPECT_EQ(first.count, 1);
        EXPECT_EQ(second.count, 1);

        dispatcher.Unsubscribe(token);

        event.type = CollisionEventType::kExit;

        dispatcher.Publish(event);

        EXPECT_EQ(first.count, 2);
        EXPECT_EQ(second.count, 1);
    }

    TEST(CollisionEvent, RestingStackIsSilent)
    {
        CollisionEventGenerator generator;

        const auto snapshots = MakeRestingStackSnapshots();

        for (std::uint64_t step = 1; step <= 600; ++step)
        {
            const auto events = generator.Generate(
                snapshots, step, true);

            EXPECT_TRUE(events.empty()) << "Step: " << step;
        }
    }

    TEST(CollisionEvent, SubthresholdContactNeverExits)
    {
        CollisionEventGenerator generator;

        const ContactSnapshot snapshot = MakePairSnapshot(0.99f);

        for (std::uint64_t step = 1; step <= 3; ++step)
        {
            const auto events = generator.Generate(
                { snapshot }, step, true);

            EXPECT_TRUE(events.empty());
        }

        EXPECT_TRUE(generator.Generate({}, 4, true).empty());
        EXPECT_TRUE(generator.Generate({}, 5, true).empty());
    }

    TEST(CollisionEvent, ReimpactWhileStillTouching)
    {
        CollisionEventGenerator generator;
        std::vector<CollisionEvent> events;

        const float speeds[] =
        {
            4.0f, 0.05f, 0.05f, 0.05f, 0.05f, 5.0f
        };

        for (std::uint64_t step = 1; step <= 8; ++step)
        {
            std::vector<ContactSnapshot> snapshots;

            if (step <= 6)
            {
                snapshots.push_back(MakePairSnapshot(speeds[step - 1]));
            }

            const auto generated = generator.Generate(snapshots, step, true);
            events.insert(events.end(), generated.begin(), generated.end());
        }

        ASSERT_EQ(events.size(), 4u);
        EXPECT_EQ(events[0].type, CollisionEventType::kEnter);
        EXPECT_EQ(events[0].step_index, 1u);
        EXPECT_EQ(events[1].type, CollisionEventType::kExit);
        EXPECT_EQ(events[1].step_index, 4u);
        EXPECT_EQ(events[2].type, CollisionEventType::kEnter);
        EXPECT_EQ(events[2].step_index, 6u);
        EXPECT_EQ(events[3].type, CollisionEventType::kExit);
        EXPECT_EQ(events[3].step_index, 8u);
    }

    TEST(CollisionEvent, OneMissingStepDoesNotExit)
    {
        CollisionEventGenerator generator;

        const auto enter = generator.Generate(
            { MakePairSnapshot(4.0f) }, 1, true);

        ASSERT_EQ(enter.size(), 1u);
        EXPECT_EQ(enter[0].type, CollisionEventType::kEnter);
        EXPECT_EQ(enter[0].step_index, 1u);

        EXPECT_TRUE(generator.Generate({}, 2, true).empty());

        EXPECT_TRUE(generator.Generate(
            { MakePairSnapshot(0.05f) }, 3, true).empty());

        EXPECT_TRUE(generator.Generate({}, 4, true).empty());

        const auto exit = generator.Generate({}, 5, true);

        ASSERT_EQ(exit.size(), 1u);
        EXPECT_EQ(exit[0].type, CollisionEventType::kExit);
        EXPECT_EQ(exit[0].step_index, 5u);
    }

    TEST(CollisionEvent, IndependentPairs)
    {
        CollisionEventGenerator generator;

        ContactSnapshot ab = MakePairSnapshot(4.0f);
        ContactSnapshot bg = MakeGroundSnapshot(
            0.1f, { 0.0f, 0.0f, 0.0f });
        ContactSnapshot ac = MakePairSnapshot(2.0f);

        bg.first = { 2, 1 };
        ac.second = { 3, 1 };

        const auto events = generator.Generate({ ab, bg, ac }, 1, true);

        ASSERT_EQ(events.size(), 2u);

        EXPECT_EQ(events[0].type, CollisionEventType::kEnter);
        EXPECT_EQ(events[0].first.slot, 1);
        EXPECT_EQ(events[0].second.slot, 2);
        EXPECT_FLOAT_EQ(events[0].impact_speed, 4.0f);

        EXPECT_EQ(events[1].type, CollisionEventType::kEnter);
        EXPECT_EQ(events[1].first.slot, 1);
        EXPECT_EQ(events[1].second.slot, 3);
        EXPECT_FLOAT_EQ(events[1].impact_speed, 2.0f);
    }

    TEST(CollisionEvent, IncompleteStepDoesNotCauseFalseExit)
    {
        CollisionEventGenerator generator;

        const auto enter = generator.Generate(
            { MakePairSnapshot(4.0f) }, 1, true);

        ASSERT_EQ(enter.size(), 1u);
        EXPECT_EQ(enter[0].type, CollisionEventType::kEnter);
        EXPECT_EQ(enter[0].step_index, 1u);

        EXPECT_TRUE(generator.Generate({}, 2, false).empty());
        EXPECT_TRUE(generator.Generate({}, 3, false).empty());

        EXPECT_TRUE(generator.Generate(
            { MakePairSnapshot(0.05f) }, 4, true).empty());
    }

}  // namespace siege_lab