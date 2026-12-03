#include "pch.h"

#include "cyclone/body.h"
#include "cyclone/collide_fine.h"
#include "entity_id.h"
#include "physics_world.h"
#include "pillar_block.h"
#include "scene_objects.h"

TEST(Entities, StableColliderAddress)
{
    siege_lab::SceneObjects<4> scene;
    siege_lab::PhysicsWorld world;

    siege_lab::EntityId id =
        scene.CreateEntity<siege_lab::PillarBlock>();

    auto* pillar =
        static_cast<siege_lab::PillarBlock*>(scene.Get(id));

    ASSERT_NE(pillar, nullptr);

    cyclone::RigidBody* body = &pillar->GetBody();
    cyclone::CollisionBox* box = &pillar->GetBox();

    pillar->RegisterPhysics(world, id);

    for (int i = 0; i < 3; ++i)
    {
        ASSERT_GE(
            scene.CreateEntity<siege_lab::PillarBlock>().slot, 0);
    }

    ASSERT_EQ(scene.GetCount(), 4u);
    ASSERT_EQ(scene.Get(id), pillar);

    EXPECT_EQ(&pillar->GetBody(), body);
    EXPECT_EQ(&pillar->GetBox(), box);
    EXPECT_EQ(world.GetRegistrationCount(), 1u);
}

TEST(Entities, SafeRemoval)
{
    siege_lab::SceneObjects<4> scene;
    siege_lab::PhysicsWorld world;

    siege_lab::EntityId id =
        scene.CreateEntity<siege_lab::PillarBlock>();

    auto* pillar = scene.Get(id);
    ASSERT_NE(pillar, nullptr);

    pillar->RegisterPhysics(world, id);
    ASSERT_EQ(world.GetRegistrationCount(), 1u);

    world.UnregisterObject(id);
    EXPECT_EQ(world.GetRegistrationCount(), 0u);

    ASSERT_TRUE(scene.RequestRemoval(id));
    scene.FlushRemovals();

    EXPECT_EQ(scene.Get(id), nullptr);
    EXPECT_EQ(scene.GetCount(), 0u);
    EXPECT_EQ(world.GetRegistrationCount(), 0u);
}