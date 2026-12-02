#pragma once
#ifndef SIEGE_LAB_LIBRARY_COLLISION_EVENT_H_
#define SIEGE_LAB_LIBRARY_COLLISION_EVENT_H_

#include <cstdint>

#include "cyclone/core.h"
#include "entity_id.h"

namespace siege_lab
{
    enum class CollisionEventType
    {
        kEnter,
        kExit
    };

    struct CollisionEvent
    {
        CollisionEventType type = CollisionEventType::kEnter;
        EntityId first{};
        EntityId second{};
        cyclone::Vector3 point{};
        cyclone::Vector3 normal{};
        float impact_speed = 0.0f;
        std::uint64_t step_index = 0;
    };
}

#endif