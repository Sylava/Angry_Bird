// Implements the base block class.

#include "block.h"

namespace siege_lab
{
    void Block::ConfigurePhysics(float _mass, Vector3 _size)
    {
        GetBody().setMass(_mass);

        m_box.halfSize = cyclone::Vector3(
            _size.x * 0.5f,
            _size.y * 0.5f,
            _size.z * 0.5f);

        ConfigureInertia(_mass, _size);
    }

    void Block::ConfigureInertia(float _mass, Vector3 _size)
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