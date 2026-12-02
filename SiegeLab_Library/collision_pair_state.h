#pragma once
#ifndef SIEGE_LAB_LIBRARY_COLLISION_PAIR_STATE_H_
#define SIEGE_LAB_LIBRARY_COLLISION_PAIR_STATE_H_

#include "contact_snapshot.h"

namespace siege_lab
{
    struct CollisionPairState
    {
        ContactSnapshot snapshot{};
        bool armed = true;
        int quiet_frames = 0;
        int missing_frames = 0;
    };
}

#endif  // SIEGE_LAB_LIBRARY_COLLISION_PAIR_STATE_H_