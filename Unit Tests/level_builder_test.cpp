#include "pch.h"

#include "level_builder.h"
#include "scene_objects.h"

TEST(LevelBuilder, CreatesPillarAndCube)
{
    siege_lab::SceneObjects<4> scene;
    siege_lab::LevelBuilder builder;

    builder.BuildPillarCube(scene);

    EXPECT_EQ(scene.GetCount(), 2u);
}