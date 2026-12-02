#pragma once
#ifndef SIEGE_LAB_LIBRARY_COLLISION_EVENT_GENERATOR_H_
#define SIEGE_LAB_LIBRARY_COLLISION_EVENT_GENERATOR_H_

#include <cstdint>
#include <vector>

#include "collision_event.h"
#include "contact_snapshot.h"
#include "collision_pair_state.h"

namespace siege_lab
{
    class CollisionEventGenerator
    {
    private:
        static constexpr float kEnterThreshold = 1.0f;
        static constexpr float kQuietThreshold = 0.2f;
        static constexpr int kQuietFramesToExit = 3;

        std::vector<CollisionPairState> m_pairs;

        static bool SameEntity(EntityId _first, EntityId _second);

        static bool SamePair(
            const ContactSnapshot& _first,
            const ContactSnapshot& _second);

        static bool IsEntityBefore(
            EntityId _first,
            EntityId _second);

        static ContactSnapshot Canonicalize(
            const ContactSnapshot& _snapshot);

        std::vector<ContactSnapshot> AggregateContacts(
            const std::vector<ContactSnapshot>& _snapshots) const;

        CollisionPairState& FindOrCreatePair(const ContactSnapshot& _snapshot);

        CollisionEvent MakeEvent(
            const ContactSnapshot& _snapshot,
            CollisionEventType _type,
            std::uint64_t _step_index) const;

        void ProcessContact(
            const ContactSnapshot& _snapshot,
            std::uint64_t _step_index,
            std::vector<CollisionEvent>& _events);

        void ProcessActivePair(
            CollisionPairState& _state,
            std::uint64_t _step_index,
            std::vector<CollisionEvent>& _events);

    public:
        std::vector<CollisionEvent> Generate(
            const std::vector<ContactSnapshot>& _snapshots,
            std::uint64_t _step_index,
            bool _detection_complete);
    };
}

#endif

