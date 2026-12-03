// Defines the dynamic cube block.

#ifndef SIEGE_LAB_CUBE_BLOCK_H_
#define SIEGE_LAB_CUBE_BLOCK_H_

#include "raylib.h"

#include "block.h"

namespace siege_lab
{
    class CubeBlock : public Block
    {
    private:
        static constexpr float kMass = 1.5f;
        static constexpr Vector3 kSize{ 1.0f, 1.0f, 1.0f };

    public:
        CubeBlock();

    protected:
        Color GetColor() const override;
    };
}

#endif