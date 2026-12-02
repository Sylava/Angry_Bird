#pragma once
#ifndef SIEGE_LAB_LIBRARY_CONTACT_SNAPSHOT_H_
#define SIEGE_LAB_LIBRARY_CONTACT_SNAPSHOT_H_

#include "cyclone/core.h"
#include "entity_id.h"

namespace siege_lab
{
    inline constexpr EntityId kWorldGround{ -2, 0 };

    struct ContactSnapshot
    {
        EntityId first{};
        EntityId second{};
        cyclone::Vector3 point{};
        cyclone::Vector3 normal{};
        float closing_speed = 0.0f;
    };
}

#endif  // SIEGE_LAB_LIBRARY_CONTACT_SNAPSHOT_H_