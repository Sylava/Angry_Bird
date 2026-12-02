#pragma once
#ifndef SIEGE_LAB_LIBRARY_PHYSICS_WORLD_H_
#define SIEGE_LAB_LIBRARY_PHYSICS_WORLD_H_

#include <cstddef>
#include <vector>
#include <array>
#include <cstdint>

#include "collision_event_generator.h"
#include "cyclone/body.h"
#include "cyclone/collide_fine.h"
#include "entity_id.h"
#include "physics_registration.h"
#include "cyclone/contacts.h"
#include "contact_snapshot.h"
#include "collision_event.h"
#include "collision_event_dispatcher.h"

namespace siege_lab
{
    class PhysicsWorld
    {
    private:
        static constexpr unsigned kMaxContacts = 256;
        static constexpr unsigned kSolverIterations = 100;
        static constexpr unsigned kMaxBoxPlaneContacts = 8;

        CollisionEventGenerator m_collision_event_generator;
        CollisionEventDispatcher m_collision_event_dispatcher;
        std::vector<CollisionEvent> m_collision_events;
        std::uint64_t m_step_index = 0;
        std::vector<PhysicsRegistration> m_registrations;
        std::vector<cyclone::CollisionPlane> m_planes;
        std::array<cyclone::Contact, kMaxContacts> m_contacts{};
        std::vector<ContactSnapshot> m_contact_snapshots;
        cyclone::CollisionData m_collision_data{};
        cyclone::ContactResolver m_resolver{ kSolverIterations };

        bool m_detection_complete = true;

        void RemoveEntityCollisionData(EntityId _id);
        void PublishCollisionEvents();
        void DetectLimitedBoxPlaneContacts(
            const cyclone::CollisionBox& _box,
            const cyclone::CollisionPlane& _plane);
        void DetectContacts();
        void DetectBoxContacts(const PhysicsRegistration& _registration);
        void DetectSphereContacts(const PhysicsRegistration& _registration);
        void ResolveContacts(float _dt);
        void RefreshColliders();
        void ResetContactData();
        void DetectPlaneContacts();
        void DetectObjectContacts();
        void GenerateCollisionEvents();

        void DetectBoxPlaneContacts(
            const cyclone::CollisionBox& _box,
            const cyclone::CollisionPlane& _plane);

        EntityId FindEntityId(
            const cyclone::RigidBody* _body) const;

        void CaptureContactSnapshots(
            const cyclone::Contact* _contacts,
            unsigned _count);

        void DetectObjectPair(
            const PhysicsRegistration& _first,
            const PhysicsRegistration& _second);
        void DetectSphereSphere(
            const PhysicsRegistration& _first,
            const PhysicsRegistration& _second);
        void DetectBoxSphere(
            const PhysicsRegistration& _box,
            const PhysicsRegistration& _sphere);
        void DetectBoxBox(
            const PhysicsRegistration& _first,
            const PhysicsRegistration& _second);
        void DetectShapePair(
            const PhysicsRegistration& _first,
            const PhysicsRegistration& _second);
        void RegisterObject(
            EntityId _id,
            cyclone::RigidBody& _body,
            cyclone::CollisionPrimitive& _collider,
            ShapeKind _kind);



    public:
        const std::vector<ContactSnapshot>& GetContactSnapshots() const;
        const std::vector<CollisionEvent>& GetCollisionEvents() const;
        void ResetCollisionHistory();

        void RegisterSphere(
            EntityId _id,
            cyclone::RigidBody& _body,
            cyclone::CollisionSphere& _sphere);
        void RegisterBox(
            EntityId _id,
            cyclone::RigidBody& _body,
            cyclone::CollisionBox& _box);

        CollisionEventDispatcher& GetCollisionEventDispatcher();
        void UnregisterObject(EntityId _id);
        std::size_t GetRegistrationCount() const;
        void Step(float _dt);
        void RegisterPlane(const cyclone::CollisionPlane& _plane);
        void Reset();

        unsigned GetContactCount() const;
        bool IsDetectionComplete() const;
    };
}  // namespace siege_lab

#endif