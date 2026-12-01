// Defines the base block class with a box collider.

#ifndef SIEGE_LAB_BLOCK_H_
#define SIEGE_LAB_BLOCK_H_

#include "cyclone/collide_fine.h"

#include "game_entity.h"

namespace siege_lab
{
    class Block : public GameEntity
    {
    protected:
        void ConfigurePhysics(float _mass, Vector3 _size);

    private:
        cyclone::CollisionBox m_box{};

        void ConfigureInertia(float _mass, Vector3 _size);
        void InitializeBody();;

    public:
        Block();

        cyclone::CollisionBox& GetBox();
    };
}

#endif  // SIEGE_LAB_BLOCK_H_