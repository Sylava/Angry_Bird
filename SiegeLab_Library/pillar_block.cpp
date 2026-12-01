#include "pillar_block.h"

namespace siege_lab
{
    PillarBlock::PillarBlock()
    {
        ConfigurePhysics(kMass, kSize);
    }

    Color PillarBlock::GetColor() const
    {
        return BROWN;
    }
}