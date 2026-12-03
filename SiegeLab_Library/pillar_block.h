// Defines the dynamic pillar block.

#ifndef SIEGE_LAB_PILLAR_BLOCK_H_
#define SIEGE_LAB_PILLAR_BLOCK_H_

#include "raylib.h"

#include "block.h"

namespace siege_lab
{
    class PillarBlock : public Block
    {
    private:
        static constexpr float kMass = 3.0f;
        static constexpr Vector3 kSize{ 1.0f, 3.0f, 1.0f };

    public:
        PillarBlock();

    protected:
        Color GetColor() const override;
    };
}

#endif