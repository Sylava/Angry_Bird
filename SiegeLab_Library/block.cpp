// Implements the base block class.

#include "block.h"

namespace siege_lab
{
    Block::Block()
    {
        m_box.body = &GetBody();
    }

    cyclone::CollisionBox& Block::GetBox()
    {
        return m_box;
    }
}