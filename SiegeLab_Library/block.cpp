// Implements the base block class.

#include "block.h"

namespace siege_lab
{
    void Block::ConfigurePhysics(float, Vector3)
    {
    }
    Block::Block()
    {
        m_box.body = &GetBody();
    }

    cyclone::CollisionBox& Block::GetBox()
    {
        return m_box;
    }

}