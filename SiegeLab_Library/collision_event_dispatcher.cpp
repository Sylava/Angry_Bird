#include "pch.h"

#include <algorithm>

#include "collision_event_dispatcher.h"

namespace siege_lab
{
    CollisionEventDispatcher::SubscriptionToken
        CollisionEventDispatcher::Subscribe(
            ICollisionListener& _listener)
    {
        const SubscriptionToken token = m_next_token++;

        m_subscriptions.push_back({ token, &_listener });

        return token;
    }

    void CollisionEventDispatcher::Unsubscribe(
        SubscriptionToken _token)
    {
        std::erase_if(
            m_subscriptions,
            [_token](const Subscription& _subscription)
            {
                return _subscription.token == _token;
            });
    }

    ICollisionListener* CollisionEventDispatcher::FindListener(
        SubscriptionToken _token) const
    {
        const auto existing = std::find_if(
            m_subscriptions.begin(), m_subscriptions.end(),
            [_token](const Subscription& _subscription)
            {
                return _subscription.token == _token;
            });

        if (existing == m_subscriptions.end())
        {
            return nullptr;
        }

        return existing->listener;
    }

    void CollisionEventDispatcher::Publish(
        const CollisionEvent& _event)
    {
        std::vector<SubscriptionToken> tokens;

        for (const Subscription& subscription : m_subscriptions)
        {
            tokens.push_back(subscription.token);
        }

        for (SubscriptionToken token : tokens)
        {
            ICollisionListener* listener = FindListener(token);

            if (listener != nullptr)
            {
                listener->OnCollision(_event);
            }
        }
    }

    void CollisionEventDispatcher::Reset()
    {
        m_subscriptions.clear();
    }
}