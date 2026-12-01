#include "pch.h"

#include "level_builder.h"
#include "scene_objects.h"

#include "entity_id.h"
#include "game_entity.h"

#include "pillar_block.h"
#include "physics_world.h"

TEST(LevelBuilder, CreatesPillarAndCube)
{
    siege_lab::SceneObjects<4> scene;
    siege_lab::LevelBuilder builder;

    builder.BuildPillarCube(scene);

    EXPECT_EQ(scene.GetCount(), 2u);
}

TEST(LevelBuilder, ReturnsValidEntityIds)
{
    siege_lab::SceneObjects<4> scene;
    siege_lab::LevelBuilder builder;

    siege_lab::LevelEntities entities =
        builder.BuildPillarCube(scene);

    EXPECT_NE(scene.Get(entities.pillar_id), nullptr);
    EXPECT_NE(scene.Get(entities.cube_id), nullptr);
    EXPECT_NE(entities.pillar_id.slot, entities.cube_id.slot);
}

TEST(LevelBuilder, PositionsPillar)
{
    siege_lab::SceneObjects<4> scene;
    siege_lab::LevelBuilder builder;

    siege_lab::LevelEntities entities =
        builder.BuildPillarCube(scene);

    siege_lab::GameEntity* pillar = scene.Get(entities.pillar_id);
    ASSERT_NE(pillar, nullptr);

    cyclone::Vector3 position = pillar->GetBody().getPosition();

    EXPECT_NEAR(position.x, 0.0f, 0.0001f);
    EXPECT_NEAR(position.y, 1.5f, 0.0001f);
    EXPECT_NEAR(position.z, 0.0f, 0.0001f);
}

TEST(LevelBuilder, PositionsCube)
{
    siege_lab::SceneObjects<4> scene;
    siege_lab::LevelBuilder builder;

    siege_lab::LevelEntities entities =
        builder.BuildPillarCube(scene);

    siege_lab::GameEntity* cube = scene.Get(entities.cube_id);
    ASSERT_NE(cube, nullptr);

    cyclone::Vector3 position = cube->GetBody().getPosition();

    EXPECT_NEAR(position.x, 0.0f, 0.0001f);
    EXPECT_NEAR(position.y, 3.5f, 0.0001f);
    EXPECT_NEAR(position.z, 0.0f, 0.0001f);
}

TEST(LevelBuilder, RejectsInsufficientCapacity)
{
    siege_lab::SceneObjects<1> scene;
    siege_lab::LevelBuilder builder;

    siege_lab::LevelEntities entities =
        builder.BuildPillarCube(scene);

    EXPECT_EQ(scene.GetCount(), 0u);
    EXPECT_EQ(entities.pillar_id.slot, -1);
    EXPECT_EQ(entities.cube_id.slot, -1);
}

TEST(LevelBuilder, PreservesExistingEntities)
{
    siege_lab::SceneObjects<2> scene;
    siege_lab::LevelBuilder builder;

    siege_lab::EntityId existing_id =
        scene.CreateEntity<siege_lab::PillarBlock>();

    siege_lab::GameEntity* existing = scene.Get(existing_id);
    ASSERT_NE(existing, nullptr);

    siege_lab::LevelEntities entities =
        builder.BuildPillarCube(scene);

    EXPECT_EQ(scene.GetCount(), 1u);
    EXPECT_EQ(scene.Get(existing_id), existing);
    EXPECT_EQ(entities.pillar_id.slot, -1);
    EXPECT_EQ(entities.cube_id.slot, -1);
}

TEST(LevelBuilder, RegistersBothBlocks)
{
    siege_lab::SceneObjects<4> scene;
    siege_lab::PhysicsWorld world;
    siege_lab::LevelBuilder builder;

    builder.BuildPillarCube(scene, world);

    EXPECT_EQ(scene.GetCount(), 2u);
    EXPECT_EQ(world.GetRegistrationCount(), 2u);
}