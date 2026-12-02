#pragma once
#ifndef SIEGE_LAB_LIBRARY_COLLISION_EVENT_DISPATCHER_H_
#define SIEGE_LAB_LIBRARY_COLLISION_EVENT_DISPATCHER_H_

#include <cstdint>
#include <vector>

#include "collision_listener.h"

namespace siege_lab
{
    class CollisionEventDispatcher
    {
    public:
        using SubscriptionToken = std::uint64_t;

        SubscriptionToken Subscribe(ICollisionListener& _listener);

        void Unsubscribe(SubscriptionToken _token);
        void Publish(const CollisionEvent& _event);
        void Reset();

    private:
        struct Subscription
        {
            SubscriptionToken token;
            ICollisionListener* listener;
        };

        std::vector<Subscription> m_subscriptions;
        SubscriptionToken m_next_token = 1;

        ICollisionListener* FindListener(
            SubscriptionToken _token) const;
    };
}

#endif