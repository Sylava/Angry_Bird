#include "pch.h"

#include "level_builder.h"
#include "scene_objects.h"

#include "entity_id.h"
#include "game_entity.h"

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