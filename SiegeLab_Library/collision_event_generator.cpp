#include <algorithm>
#include <utility>
#include "pch.h"
#include "collision_event_generator.h"

namespace siege_lab
{
    std::vector<CollisionEvent> CollisionEventGenerator::Generate(
        const std::vector<ContactSnapshot>& _snapshots,
        std::uint64_t _step_index,
        bool _detection_complete)
    {
        std::vector<CollisionEvent> events;

        const auto aggregated = AggregateContacts(_snapshots);

        for (const ContactSnapshot& snapshot : aggregated)
        {
            ProcessContact(snapshot, _step_index, events);
        }

        if (_detection_complete)
        {
            ProcessMissingPairs(aggregated, _step_index, events);
        }

        return events;
    }

    bool CollisionEventGenerator::SameEntity(
        EntityId _first,
        EntityId _second)
    {
        return _first.slot == _second.slot &&
            _first.generation == _second.generation;
    }

    bool CollisionEventGenerator::SamePair(
        const ContactSnapshot& _first,
        const ContactSnapshot& _second)
    {
        return SameEntity(_first.first, _second.first) &&
            SameEntity(_first.second, _second.second);
    }

    std::vector<ContactSnapshot>
        CollisionEventGenerator::AggregateContacts(
            const std::vector<ContactSnapshot>& _snapshots) const
    {
        std::vector<ContactSnapshot> aggregated;

        for (const ContactSnapshot& raw_snapshot : _snapshots)
        {
            const ContactSnapshot snapshot = Canonicalize(raw_snapshot);

            auto existing = std::find_if(
                aggregated.begin(), aggregated.end(),
                [&snapshot](const ContactSnapshot& _candidate)
                {
                    return SamePair(snapshot, _candidate);
                });

            if (existing == aggregated.end())
            {
                aggregated.push_back(snapshot);
            }
            else if (snapshot.closing_speed > existing->closing_speed)
            {
                *existing = snapshot;
            }
        }

        return aggregated;
    }

    CollisionPairState& CollisionEventGenerator::FindOrCreatePair(const ContactSnapshot& _snapshot)
    {
        auto existing = std::find_if(
            m_pairs.begin(), m_pairs.end(),
            [&_snapshot](const CollisionPairState& _state)
            {
                return SamePair(_state.snapshot, _snapshot);
            });

        if (existing != m_pairs.end())
        {
            return *existing;
        }

        CollisionPairState state{};
        state.snapshot = _snapshot;

        m_pairs.push_back(state);

        return m_pairs.back();
    }

    CollisionEvent CollisionEventGenerator::MakeEvent(
        const ContactSnapshot& _snapshot,
        CollisionEventType _type,
        std::uint64_t _step_index) const
    {
        CollisionEvent event{};
        event.type = _type;
        event.first = _snapshot.first;
        event.second = _snapshot.second;
        event.point = _snapshot.point;
        event.normal = _snapshot.normal;
        event.impact_speed = _snapshot.closing_speed;
        event.step_index = _step_index;

        return event;
    }

    void CollisionEventGenerator::ProcessContact(
        const ContactSnapshot& _snapshot,
        std::uint64_t _step_index,
        std::vector<CollisionEvent>& _events)
    {
        CollisionPairState& state = FindOrCreatePair(_snapshot);
        state.snapshot = _snapshot;
        state.missing_frames = 0;

        if (!state.armed)
        {
            ProcessActivePair(state, _step_index, _events);
            return;
        }

        if (_snapshot.closing_speed >= kEnterThreshold)
        {
            state.armed = false;
            state.quiet_frames = 0;

            _events.push_back(MakeEvent(
                _snapshot, CollisionEventType::kEnter, _step_index));
        }
    }

    void CollisionEventGenerator::ProcessActivePair(
        CollisionPairState& _state,
        std::uint64_t _step_index,
        std::vector<CollisionEvent>& _events)
    {
        _state.quiet_frames =
            _state.snapshot.closing_speed <= kQuietThreshold
            ? _state.quiet_frames + 1 : 0;

        if (_state.quiet_frames >= kQuietFramesToExit)
        {
            _state.armed = true;
            _state.quiet_frames = 0;

            _events.push_back(MakeEvent(
                _state.snapshot,
                CollisionEventType::kExit,
                _step_index));
        }
    }

    bool CollisionEventGenerator::IsEntityBefore(
        EntityId _first,
        EntityId _second)
    {
        if (SameEntity(_first, kWorldGround))
        {
            return false;
        }

        if (SameEntity(_second, kWorldGround))
        {
            return true;
        }

        if (_first.slot != _second.slot)
        {
            return _first.slot < _second.slot;
        }

        return _first.generation < _second.generation;
    }

    ContactSnapshot CollisionEventGenerator::Canonicalize(
        const ContactSnapshot& _snapshot)
    {
        ContactSnapshot snapshot = _snapshot;

        if (IsEntityBefore(snapshot.second, snapshot.first))
        {
            std::swap(snapshot.first, snapshot.second);
            snapshot.normal *= -1.0f;
        }

        return snapshot;
    }

    void CollisionEventGenerator::Reset()
    {
        m_pairs.clear();
    }

    void CollisionEventGenerator::ProcessMissingPair(
        CollisionPairState& _state,
        std::uint64_t _step_index,
        std::vector<CollisionEvent>& _events)
    {
        _state.quiet_frames = 0;

        if (_state.armed)
        {
            return;
        }

        ++_state.missing_frames;

        if (_state.missing_frames >= kMissingFramesToExit)
        {
            _state.armed = true;
            _state.missing_frames = 0;

            _events.push_back(MakeEvent(
                _state.snapshot,
                CollisionEventType::kExit,
                _step_index));
        }
    }

    void CollisionEventGenerator::ProcessMissingPairs(
        const std::vector<ContactSnapshot>& _snapshots,
        std::uint64_t _step_index,
        std::vector<CollisionEvent>& _events)
    {
        for (CollisionPairState& state : m_pairs)
        {
            const auto existing = std::find_if(
                _snapshots.begin(), _snapshots.end(),
                [&state](const ContactSnapshot& _snapshot)
                {
                    return SamePair(state.snapshot, _snapshot);
                });

            if (existing == _snapshots.end())
            {
                ProcessMissingPair(state, _step_index, _events);
            }
        }
    }

    void CollisionEventGenerator::RemoveEntity(EntityId _id)
    {
        std::erase_if(m_pairs,
            [_id](const CollisionPairState& _state)
            {
                return SameEntity(_state.snapshot.first, _id)
                    || SameEntity(_state.snapshot.second, _id);
            });
    }

    std::size_t CollisionEventGenerator::GetActivePairCount() const
    {
        return static_cast<std::size_t>(std::count_if(
            m_pairs.begin(), m_pairs.end(),
            [](const CollisionPairState& _state)
            {
                return !_state.armed;
            }));
    }
}