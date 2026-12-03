// Defines the base block class with a box collider.

#ifndef SIEGE_LAB_BLOCK_H_
#define SIEGE_LAB_BLOCK_H_

#include "cyclone/collide_fine.h"

#include "game_entity.h"

#include "entity_id.h"
#include "physics_world.h"
#include "trajectory_obstacle.h"

namespace siege_lab
{
    class Block : public GameEntity
    {
    protected:
        void ConfigurePhysics(float _mass, Vector3 _size);
        virtual Color GetColor() const = 0;

    private:
        cyclone::CollisionBox m_box{};

        void ConfigureInertia(float _mass, Vector3 _size);
        void InitializeBody();;

    public:
        Block();

        cyclone::CollisionBox& GetBox();

        void RegisterPhysics(PhysicsWorld& _world, EntityId _id) override;

        void Draw() override;

        void SetPosition(Vector3 _position);

        TrajectoryObstacle GetTrajectoryObstacle();
    };
}

#endif  // SIEGE_LAB_BLOCK_H_