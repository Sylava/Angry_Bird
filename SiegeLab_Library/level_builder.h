// Defines the level construction class.

#ifndef SIEGE_LAB_LEVEL_BUILDER_H_
#define SIEGE_LAB_LEVEL_BUILDER_H_

#include <cstddef>

#include "cube_block.h"
#include "entity_id.h"
#include "pillar_block.h"
#include "scene_objects.h"

namespace siege_lab
{
    struct LevelEntities
    {
        EntityId pillar_id{};
        EntityId cube_id{};
    };

    class LevelBuilder
    {
    public:
        template<std::size_t Capacity>
        LevelEntities BuildPillarCube(SceneObjects<Capacity>& _scene)
        {
            LevelEntities entities;

            entities.pillar_id =
                _scene.template CreateEntity<PillarBlock>();

            entities.cube_id =
                _scene.template CreateEntity<CubeBlock>();

            return entities;
        }
    };
}

#endif