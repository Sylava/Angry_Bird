#pragma once
// Defines the level construction class.

#ifndef SIEGE_LAB_LEVEL_BUILDER_H_
#define SIEGE_LAB_LEVEL_BUILDER_H_

#include <cstddef>

#include "scene_objects.h"

namespace siege_lab
{
    class LevelBuilder
    {
    public:
        template<std::size_t Capacity>
        void BuildPillarCube(SceneObjects<Capacity>&)
        {
        }
    };
}

#endif