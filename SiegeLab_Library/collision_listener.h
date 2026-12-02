#pragma once
#ifndef SIEGE_LAB_LIBRARY_COLLISION_LISTENER_H_
#define SIEGE_LAB_LIBRARY_COLLISION_LISTENER_H_

#include "collision_event.h"

namespace siege_lab
{
    class ICollisionListener
    {
    public:
        virtual ~ICollisionListener() = default;

        virtual void OnCollision(
            const CollisionEvent& _event) = 0;
    };
}

#endif