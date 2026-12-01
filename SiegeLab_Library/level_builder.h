// Defines the level construction class.

#ifndef SIEGE_LAB_LEVEL_BUILDER_H_
#define SIEGE_LAB_LEVEL_BUILDER_H_

#include <cstddef>

#include <raylib.h>

#include "cube_block.h"
#include "entity_id.h"
#include "game_entity.h"
#include "physics_world.h"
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
    private:
        template<typename T, std::size_t Capacity>
        EntityId CreateBlock(SceneObjects<Capacity>& _scene,
            Vector3 _position)
        {
            EntityId id = _scene.template CreateEntity<T>();

            T* block = static_cast<T*>(_scene.Get(id));

            if (block != nullptr)
            {
                block->SetPosition(_position);
            }

            return id;
        }

        template<std::size_t Capacity>
        void RegisterEntity(SceneObjects<Capacity>& _scene,
            PhysicsWorld& _world,
            EntityId _id)
        {
            GameEntity* entity = _scene.Get(_id);

            if (entity != nullptr)
            {
                entity->RegisterPhysics(_world, _id);
            }
        }

    public:
        template<std::size_t Capacity>
        LevelEntities BuildPillarCube(SceneObjects<Capacity>& _scene)
        {
            if (Capacity - _scene.GetCount() < 2)
            {
                return {};
            }

            LevelEntities entities;

            entities.pillar_id =
                CreateBlock<PillarBlock>(_scene, { 0.0f, 1.5f, 0.0f });

            entities.cube_id =
                CreateBlock<CubeBlock>(_scene, { 0.0f, 3.5f, 0.0f });

            return entities;
        }

        template<std::size_t Capacity>
        LevelEntities BuildPillarCube(SceneObjects<Capacity>& _scene,
            PhysicsWorld& _world)
        {
            LevelEntities entities = BuildPillarCube(_scene);

            RegisterEntity(_scene, _world, entities.pillar_id);
            RegisterEntity(_scene, _world, entities.cube_id);

            return entities;
        }
    };
}

#endif