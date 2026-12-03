#include "cube_block.h"

namespace siege_lab
{
    CubeBlock::CubeBlock()
    {
        ConfigurePhysics(kMass, kSize);
    }

    Color CubeBlock::GetColor() const
    {
        return BEIGE;
    }
}