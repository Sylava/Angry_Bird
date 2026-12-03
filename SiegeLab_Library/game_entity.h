// Defines the base class for game entities with a rigid body.

#ifndef SIEGE_LAB_GAME_ENTITY_H_
#define SIEGE_LAB_GAME_ENTITY_H_

#include "raylib.h"

#include "cyclone/body.h"

#include "entity_id.h"

namespace siege_lab
{
    class PhysicsWorld;

    struct CollisionContact
    {
        Vector3 point;
        Vector3 normal;
        float penetration;
    };

    class GameEntity
    {
    private:
        cyclone::RigidBody m_body{};

    public:
        virtual ~GameEntity() = default;

        cyclone::RigidBody& GetBody()
        {
            return m_body;
        }

        virtual void Draw() = 0;

        virtual void RegisterPhysics(
            PhysicsWorld&, EntityId)
        {
        }
    };
}

#endif  // SIEGE_LAB_GAME_ENTITY_H_