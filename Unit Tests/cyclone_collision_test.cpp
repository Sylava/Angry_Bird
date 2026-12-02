#include "pch.h"

#include "gtest/gtest.h"
#include "cyclone/body.h"
#include "cyclone/collide_fine.h"
#include "cyclone/contacts.h"

namespace siege_lab
{

    ////////////////    FUNCTIONS    ////////////////


    void InitializeSubmergedBox(
        cyclone::RigidBody& _body,
        cyclone::CollisionBox& _box)
    {
        _body.setPosition(0.0f, -2.0f, 0.0f);
        _body.setOrientation(1.0f, 0.0f, 0.0f, 0.0f);
        _body.calculateDerivedData();

        _box.body = &_body;
        _box.halfSize = cyclone::Vector3(0.5f, 0.5f, 0.5f);
        _box.calculateInternals();
    }

    void ExpectFullContactBuffer(
        const cyclone::CollisionData& _data,
        const cyclone::Contact* _contacts)
    {
        EXPECT_EQ(_data.contactCount, 4u);
        EXPECT_EQ(_data.contactsLeft, 0);
        EXPECT_EQ(_data.contacts, &_contacts[5]);

        EXPECT_FLOAT_EQ(_contacts[0].penetration, 123.0f);
        EXPECT_FLOAT_EQ(_contacts[5].penetration, 456.0f);
    }

    void InitializeContactBody(
        cyclone::RigidBody& _body,
        const cyclone::Vector3& _position,
        const cyclone::Vector3& _velocity,
        const cyclone::Vector3& _rotation)
    {
        _body.setMass(1.0f);

        cyclone::Matrix3 inertia{};
        inertia.setDiagonal(1.0f, 1.0f, 1.0f);

        _body.setInertiaTensor(inertia);
        _body.setPosition(_position);
        _body.setOrientation(1.0f, 0.0f, 0.0f, 0.0f);
        _body.setVelocity(_velocity);
        _body.setRotation(_rotation);
        _body.setAcceleration(0.0f, 0.0f, 0.0f);
        _body.setDamping(1.0f, 1.0f);
        _body.setCanSleep(false);
        _body.setAwake(true);
        _body.calculateDerivedData();
    }

    void InitializeFixedContactBody(cyclone::RigidBody& _body)
    {
        InitializeContactBody(
            _body,
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f });

        cyclone::Matrix3 inverse_inertia{};
        inverse_inertia.setDiagonal(0.0f, 0.0f, 0.0f);

        _body.setInverseMass(0.0f);
        _body.setInverseInertiaTensor(inverse_inertia);
        _body.calculateDerivedData();
    }

    void InitializeContact(
        cyclone::Contact& _contact,
        cyclone::RigidBody& _first,
        cyclone::RigidBody* _second,
        const cyclone::Vector3& _point,
        const cyclone::Vector3& _normal,
        float _penetration)
    {
        _contact.setBodyData(&_first, _second, 0.0f, 0.0f);
        _contact.contactPoint = _point;
        _contact.contactNormal = _normal;
        _contact.penetration = _penetration;
    }


    ////////////////    TESTS    ////////////////




    TEST(PhysicsWorld, ContactBufferNeverOverflows)
    {
        cyclone::RigidBody body{};
        cyclone::CollisionBox box{};
        InitializeSubmergedBox(body, box);

        cyclone::CollisionPlane ground{};
        ground.direction = { 0.0f, 1.0f, 0.0f };

        cyclone::Contact contacts[6]{};
        contacts[0].penetration = 123.0f;
        contacts[5].penetration = 456.0f;

        cyclone::CollisionData data{};
        data.contactArray = &contacts[1];
        data.reset(4);

        EXPECT_EQ(cyclone::CollisionDetector::boxAndHalfSpace(
            box, ground, &data), 4u);

        ExpectFullContactBuffer(data, contacts);

        if (data.contactsLeft > 0)
        {
            cyclone::CollisionDetector::boxAndHalfSpace(
                box, ground, &data);
        }

        ExpectFullContactBuffer(data, contacts);
    }

    TEST(CyclonePatch, ClosingSpeedIsExposed)
    {
        cyclone::RigidBody first{};
        cyclone::RigidBody second{};

        InitializeContactBody(first,
            { -0.5f, 0.0f, 0.0f },
            { 4.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f });

        InitializeContactBody(second,
            { 0.5f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f });

        cyclone::Contact contact{};
        InitializeContact(contact, first, &second,
            { 0.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 0.0f);

        cyclone::ContactResolver resolver(100);
        resolver.setIterations(100, 100);

        int calls = 0;
        resolver.resolveContacts(&contact, 1, 1.0f / 60.0f,
            [&calls](const cyclone::Contact* _contacts, unsigned _count)
            {
                ++calls;
                ASSERT_EQ(_count, 1u);
                EXPECT_NEAR(_contacts[0].getClosingSpeed(), 4.0f, 0.001f);
            });

        EXPECT_EQ(calls, 1);
    }

    TEST(CyclonePatch, ContactPointRotationIsIncluded)
    {
        cyclone::RigidBody first{};
        cyclone::RigidBody second{};

        InitializeContactBody(first,
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 2.0f });

        InitializeFixedContactBody(second);

        cyclone::Contact contact{};
        InitializeContact(contact, first, &second,
            { 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, 0.0f);

        cyclone::ContactResolver resolver(100);
        resolver.setIterations(100, 100);

        int calls = 0;
        resolver.resolveContacts(&contact, 1, 1.0f / 60.0f,
            [&calls](const cyclone::Contact* _contacts, unsigned _count)
            {
                ++calls;
                ASSERT_EQ(_count, 1u);
                EXPECT_NEAR(_contacts[0].getClosingSpeed(), 2.0f, 0.01f);
            });

        EXPECT_EQ(calls, 1);
    }

    TEST(CyclonePatch, ObserverRunsBeforeResolution)
    {
        cyclone::RigidBody first{};
        cyclone::RigidBody second{};

        InitializeContactBody(first,
            { -0.45f, 0.0f, 0.0f },
            { 4.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f });

        InitializeContactBody(second,
            { 0.45f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f });

        cyclone::Contact contact{};
        InitializeContact(contact, first, &second,
            { 0.0f, 0.0f, 0.0f }, { -1.0f, 0.0f, 0.0f }, 0.1f);

        cyclone::ContactResolver resolver(100);
        resolver.setIterations(100, 100);

        int calls = 0;

        const auto observer =
            [&](const cyclone::Contact* _contacts, unsigned _count)
            {
                ++calls;
                ASSERT_EQ(_count, 1u);

                EXPECT_NEAR(_contacts[0].getClosingSpeed(), 4.0f, 0.001f);
                EXPECT_NEAR(first.getPosition().x, -0.45f, 0.001f);
                EXPECT_NEAR(second.getPosition().x, 0.45f, 0.001f);
                EXPECT_NEAR(first.getVelocity().x, 4.0f, 0.001f);
            };

        resolver.resolveContacts(&contact, 1, 1.0f / 60.0f, observer);

        EXPECT_EQ(calls, 1);
        EXPECT_LT(first.getPosition().x, -0.45f);
        EXPECT_GT(second.getPosition().x, 0.45f);

        EXPECT_NEAR(first.getVelocity().x, 2.0f, 0.001f);
        EXPECT_NEAR(second.getVelocity().x, 2.0f, 0.001f);

        resolver.resolveContacts(nullptr, 0, 1.0f / 60.0f, observer);

        EXPECT_EQ(calls, 1);
    }
}