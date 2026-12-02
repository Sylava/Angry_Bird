#include <vector>
#include <algorithm>
#include <array>

#include "physics_world.h"

namespace siege_lab
{
    void PhysicsWorld::UnregisterObject(EntityId _id)
    {
        std::erase_if(
            m_registrations,
            [_id](const PhysicsRegistration& _registration)
            {
                return _registration.id.slot == _id.slot &&
                    _registration.id.generation == _id.generation;
            });
    }

    std::size_t PhysicsWorld::GetRegistrationCount() const
    {
        return m_registrations.size();
    }

    void PhysicsWorld::Step(float _dt)
    {
        for (const PhysicsRegistration& registration : m_registrations)
        {
            if (registration.body->getInverseMass() > 0.0f)
            {
                registration.body->integrate(_dt);
            }
        }

        RefreshColliders();
        DetectContacts();
        ResolveContacts(_dt);
        RefreshColliders();
    }

    void PhysicsWorld::RegisterPlane(
        const cyclone::CollisionPlane& _plane)
    {
        m_planes.push_back(_plane);
    }

    unsigned PhysicsWorld::GetContactCount() const
    {
        return m_collision_data.contactCount;
    }

    void PhysicsWorld::DetectSphereContacts(
        const PhysicsRegistration& _registration)
    {
        const cyclone::CollisionSphere& sphere =
            static_cast<const cyclone::CollisionSphere&>(
                *_registration.collider);

        for (const cyclone::CollisionPlane& plane : m_planes)
        {
            if (m_collision_data.contactsLeft <= 0)
            {
                m_detection_complete = false;
                return;
            }

            cyclone::CollisionDetector::sphereAndHalfSpace(
                sphere, plane, &m_collision_data);
        }
    }

    void PhysicsWorld::DetectBoxContacts(
        const PhysicsRegistration& _registration)
    {
        const cyclone::CollisionBox& box =
            static_cast<const cyclone::CollisionBox&>(
                *_registration.collider);

        for (const cyclone::CollisionPlane& plane : m_planes)
        {
            if (m_collision_data.contactsLeft <= 0)
            {
                m_detection_complete = false;
                return;
            }

            DetectBoxPlaneContacts(box, plane);
        }
    }

    void PhysicsWorld::DetectObjectContacts()
    {
        for (std::size_t i = 0; i < m_registrations.size(); ++i)
        {
            for (std::size_t j = i + 1;
                j < m_registrations.size(); ++j)
            {
                DetectObjectPair(
                    m_registrations[i], m_registrations[j]);
            }
        }
    }

    void PhysicsWorld::DetectObjectPair(
        const PhysicsRegistration& _first,
        const PhysicsRegistration& _second)
    {
        if (_first.body == _second.body ||
            (_first.body->getInverseMass() <= 0.0f &&
                _second.body->getInverseMass() <= 0.0f))
        {
            return;
        }

        if (m_collision_data.contactsLeft <= 0)
        {
            m_detection_complete = false;
            return;
        }

        DetectShapePair(_first, _second);
    }

    void PhysicsWorld::DetectShapePair(
        const PhysicsRegistration& _first,
        const PhysicsRegistration& _second)
    {
        if (_first.kind == ShapeKind::kSphere &&
            _second.kind == ShapeKind::kSphere)
        {
            DetectSphereSphere(_first, _second);
        }
        else if (_first.kind == ShapeKind::kBox &&
            _second.kind == ShapeKind::kBox)
        {
            DetectBoxBox(_first, _second);
        }
        else if (_first.kind == ShapeKind::kBox)
        {
            DetectBoxSphere(_first, _second);
        }
        else
        {
            DetectBoxSphere(_second, _first);
        }
    }

    void PhysicsWorld::DetectBoxSphere(
        const PhysicsRegistration& _box,
        const PhysicsRegistration& _sphere)
    {
        const cyclone::CollisionBox& box =
            static_cast<const cyclone::CollisionBox&>(
                *_box.collider);

        const cyclone::CollisionSphere& sphere =
            static_cast<const cyclone::CollisionSphere&>(
                *_sphere.collider);

        cyclone::CollisionDetector::boxAndSphere(
            box, sphere, &m_collision_data);
    }

    void PhysicsWorld::DetectBoxBox(
        const PhysicsRegistration& _first,
        const PhysicsRegistration& _second)
    {
        const cyclone::CollisionBox& first =
            static_cast<const cyclone::CollisionBox&>(
                *_first.collider);

        const cyclone::CollisionBox& second =
            static_cast<const cyclone::CollisionBox&>(
                *_second.collider);

        cyclone::CollisionDetector::boxAndBox(
            first, second, &m_collision_data);
    }

    void PhysicsWorld::DetectSphereSphere(
        const PhysicsRegistration& _first,
        const PhysicsRegistration& _second)
    {
        const cyclone::CollisionSphere& first =
            static_cast<const cyclone::CollisionSphere&>(
                *_first.collider);

        const cyclone::CollisionSphere& second =
            static_cast<const cyclone::CollisionSphere&>(
                *_second.collider);

        cyclone::CollisionDetector::sphereAndSphere(
            first, second, &m_collision_data);
    }

    void PhysicsWorld::DetectContacts()
    {
        ResetContactData();
        DetectPlaneContacts();
        DetectObjectContacts();
    }

    void PhysicsWorld::ResolveContacts(float _dt)
    {
        if (m_collision_data.contactCount == 0)
        {
            return;
        }

        m_resolver.setIterations(kSolverIterations, kSolverIterations);

        m_resolver.resolveContacts(
            m_contacts.data(),
            m_collision_data.contactCount,
            _dt,
            [this](const cyclone::Contact* _contacts, unsigned _count)
            {
                CaptureContactSnapshots(_contacts, _count);
            });
    }

    void PhysicsWorld::RefreshColliders()
    {
        for (const PhysicsRegistration& registration : m_registrations)
        {
            registration.body->calculateDerivedData();
            registration.collider->calculateInternals();
        }
    }

    void PhysicsWorld::RegisterSphere(
        EntityId _id,
        cyclone::RigidBody& _body,
        cyclone::CollisionSphere& _sphere)
    {
        RegisterObject(_id, _body, _sphere, ShapeKind::kSphere);
    }

    void PhysicsWorld::RegisterBox(
        EntityId _id,
        cyclone::RigidBody& _body,
        cyclone::CollisionBox& _box)
    {
        RegisterObject(_id, _body, _box, ShapeKind::kBox);
    }

    void PhysicsWorld::RegisterObject(
        EntityId _id,
        cyclone::RigidBody& _body,
        cyclone::CollisionPrimitive& _collider,
        ShapeKind _kind)
    {
        for (const PhysicsRegistration& registration : m_registrations)
        {
            if ((registration.id.slot == _id.slot &&
                registration.id.generation == _id.generation) ||
                registration.body == &_body)
            {
                return;
            }
        }

        m_registrations.push_back(
            { _id, &_body, &_collider, _kind });
    }

    void PhysicsWorld::ResetContactData()
    {
        m_contact_snapshots.clear();
        m_detection_complete = true;

        m_collision_data.contactArray = m_contacts.data();
        m_collision_data.reset(kMaxContacts);

        m_collision_data.friction = 0.5f;
        m_collision_data.restitution = 0.0f;
        m_collision_data.tolerance = 0.0f;
    }

    void PhysicsWorld::DetectPlaneContacts()
    {
        for (const PhysicsRegistration& registration : m_registrations)
        {
            if (registration.body->getInverseMass() <= 0.0f)
            {
                continue;
            }

            if (registration.kind == ShapeKind::kSphere)
            {
                DetectSphereContacts(registration);
            }
            else if (registration.kind == ShapeKind::kBox)
            {
                DetectBoxContacts(registration);
            }
        }
    }

    bool PhysicsWorld::IsDetectionComplete() const
    {
        return m_detection_complete;
    }

    void PhysicsWorld::Reset()
    {
        m_registrations.clear();
        m_planes.clear();

        ResetContactData();
    }

    void PhysicsWorld::DetectLimitedBoxPlaneContacts(
        const cyclone::CollisionBox& _box,
        const cyclone::CollisionPlane& _plane)
    {
        std::array<cyclone::Contact, kMaxBoxPlaneContacts> contacts{};
        cyclone::CollisionData data{};
        data.contactArray = contacts.data();
        data.reset(kMaxBoxPlaneContacts);
        data.friction = m_collision_data.friction;
        data.restitution = m_collision_data.restitution;
        data.tolerance = m_collision_data.tolerance;

        const unsigned count =
            cyclone::CollisionDetector::boxAndHalfSpace(
                _box, _plane, &data);
        const unsigned available =
            static_cast<unsigned>(m_collision_data.contactsLeft);
        const unsigned copied = std::min(count, available);

        std::copy_n(contacts.data(), copied, m_collision_data.contacts);
        m_collision_data.addContacts(copied);
        m_detection_complete = m_detection_complete && copied == count;
    }

    void PhysicsWorld::DetectBoxPlaneContacts(
        const cyclone::CollisionBox& _box,
        const cyclone::CollisionPlane& _plane)
    {
        if (m_collision_data.contactsLeft < kMaxBoxPlaneContacts)
        {
            DetectLimitedBoxPlaneContacts(_box, _plane);
        }
        else
        {
            cyclone::CollisionDetector::boxAndHalfSpace(
                _box, _plane, &m_collision_data);
        }
    }

    const std::vector<ContactSnapshot>& PhysicsWorld::GetContactSnapshots() const
    {
        return m_contact_snapshots;
    }

    EntityId PhysicsWorld::FindEntityId(
        const cyclone::RigidBody* _body) const
    {
        if (_body == nullptr)
        {
            return kWorldGround;
        }

        for (const PhysicsRegistration& registration : m_registrations)
        {
            if (registration.body == _body)
            {
                return registration.id;
            }
        }

        return {};
    }

    void PhysicsWorld::CaptureContactSnapshots(
        const cyclone::Contact* _contacts,
        unsigned _count)
    {
        for (unsigned i = 0; i < _count; ++i)
        {
            const cyclone::Contact& contact = _contacts[i];

            ContactSnapshot snapshot{};
            snapshot.first = FindEntityId(contact.body[0]);
            snapshot.second = FindEntityId(contact.body[1]);
            snapshot.point = contact.contactPoint;
            snapshot.normal = contact.contactNormal;
            snapshot.closing_speed = contact.getClosingSpeed();

            m_contact_snapshots.push_back(snapshot);
        }
    }
}  // namespace siege_lab