#include "pch.h"

#include "gtest/gtest.h"
#include "cyclone/body.h"
#include "cyclone/collide_fine.h"
#include "cyclone/contacts.h"

namespace siege_lab
{

    ////////////////    FUNCTIONS    ////////////////


    class TestContact : public cyclone::Contact
    {
    public:
        void Prepare(float _dt)
        {
            calculateInternals(_dt);
        }
    };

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
        _body.setPosition(_position);
        _body.setOrientation(1.0f, 0.0f, 0.0f, 0.0f);
        _body.setVelocity(_velocity);
        _body.setRotation(_rotation);
        _body.setAcceleration(0.0f, 0.0f, 0.0f);
        _body.setAwake(true);
        _body.calculateDerivedData();
    }

    void PrepareContact(
        TestContact& _contact,
        cyclone::RigidBody& _first,
        cyclone::RigidBody* _second,
        const cyclone::Vector3& _point,
        const cyclone::Vector3& _normal)
    {
        _contact.setBodyData(&_first, _second, 0.5f, 0.0f);
        _contact.contactPoint = _point;
        _contact.contactNormal = _normal;
        _contact.penetration = 0.0f;
        _contact.Prepare(1.0f / 60.0f);
    }

    void InitializeResolverBody(
        cyclone::RigidBody& _body,
        float _x = 0.0f,
        float _speed = 5.0f)
    {
        InitializeContactBody(_body,
            { _x, 0.5f, 0.0f },
            { 0.0f, -_speed, 0.0f },
            { 0.0f, 0.0f, 0.0f });

        _body.setMass(1.0f);

        cyclone::Matrix3 inertia{};
        inertia.setDiagonal(1.0f, 1.0f, 1.0f);
        _body.setInertiaTensor(inertia);

        _body.setCanSleep(false);
        _body.calculateDerivedData();
    }

    void InitializeResolverContact(
        cyclone::Contact& _contact,
        cyclone::RigidBody& _body)
    {
        _contact.setBodyData(&_body, nullptr, 0.0f, 0.0f);
        _contact.contactPoint = _body.getPosition();
        _contact.contactPoint.y = 0.0f;
        _contact.contactNormal = { 0.0f, 1.0f, 0.0f };
        _contact.penetration = 0.0f;
    }




    ////////////////    TESTS    ////////////////




    TEST(CycloneCollision, BoxPlaneContactCapacity)
    {
        cyclone::RigidBody body{};
        cyclone::CollisionBox box{};
        InitializeSubmergedBox(body, box);

        cyclone::CollisionPlane ground{};
        ground.direction = cyclone::Vector3(0.0f, 1.0f, 0.0f);

        cyclone::Contact contacts[6]{};
        contacts[0].penetration = 123.0f;
        contacts[5].penetration = 456.0f;

        cyclone::CollisionData data{};
        data.contactArray = &contacts[1];
        data.reset(4);

        EXPECT_EQ(cyclone::CollisionDetector::boxAndHalfSpace(
            box, ground, &data), 4u);
        ExpectFullContactBuffer(data, contacts);

        EXPECT_EQ(cyclone::CollisionDetector::boxAndHalfSpace(
            box, ground, &data), 0u);
        ExpectFullContactBuffer(data, contacts);
    }

    TEST(CycloneCollision, ClosingSpeedForApproachingBody)
    {
        cyclone::RigidBody body{};
        InitializeContactBody(body,
            { 0.0f, 0.5f, 0.0f },
            { 0.0f, -5.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f });

        TestContact contact{};
        PrepareContact(contact, body, nullptr,
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f });

        EXPECT_FLOAT_EQ(contact.getClosingSpeed(), 5.0f);
    }

    TEST(CycloneCollision, ClosingSpeedForStationaryBody)
    {
        cyclone::RigidBody body{};
        InitializeContactBody(body,
            { 0.0f, 0.5f, 0.0f },
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f });

        TestContact contact{};
        PrepareContact(contact, body, nullptr,
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f });

        EXPECT_FLOAT_EQ(contact.getClosingSpeed(), 0.0f);
    }

    TEST(CycloneCollision, ClosingSpeedForSeparatingBody)
    {
        cyclone::RigidBody body{};
        InitializeContactBody(body,
            { 0.0f, 0.5f, 0.0f },
            { 0.0f, 5.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f });

        TestContact contact{};
        PrepareContact(contact, body, nullptr,
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f });

        EXPECT_FLOAT_EQ(contact.getClosingSpeed(), 0.0f);
    }

    TEST(CycloneCollision, ClosingSpeedIncludesRotation)
    {
        cyclone::RigidBody body{};
        InitializeContactBody(body,
            { 0.0f, 0.5f, 0.0f },
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, -4.0f });

        TestContact contact{};
        PrepareContact(contact, body, nullptr,
            { 0.5f, 0.0f, 0.0f },
            { 0.0f, 1.0f, 0.0f });

        EXPECT_FLOAT_EQ(contact.getClosingSpeed(), 2.0f);
    }

    TEST(CycloneCollision, ClosingSpeedBetweenTwoBodies)
    {
        cyclone::RigidBody first{};
        InitializeContactBody(first,
            { -0.5f, 0.0f, 0.0f },
            { 3.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f });

        cyclone::RigidBody second{};
        InitializeContactBody(second,
            { 0.5f, 0.0f, 0.0f },
            { -2.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f });

        TestContact contact{};
        PrepareContact(contact, first, &second,
            { 0.0f, 0.0f, 0.0f },
            { -1.0f, 0.0f, 0.0f });

        EXPECT_FLOAT_EQ(contact.getClosingSpeed(), 5.0f);
    }

    TEST(CycloneCollision, ObserverReceivesPreSolveClosingSpeed)
    {
        cyclone::RigidBody body{};
        InitializeResolverBody(body);

        cyclone::Contact contact{};
        contact.setBodyData(&body, nullptr, 0.0f, 0.0f);
        contact.contactPoint = { 0.0f, 0.0f, 0.0f };
        contact.contactNormal = { 0.0f, 1.0f, 0.0f };
        contact.penetration = 0.0f;

        cyclone::ContactResolver resolver{ 100 };
        unsigned calls = 0;
        float closing_speed = -1.0f;

        resolver.resolveContacts(&contact, 1, 1.0f / 60.0f,
            [&](const cyclone::Contact* _contacts, unsigned _count)
            {
                ++calls;
                EXPECT_EQ(_count, 1u);
                closing_speed = _contacts[0].getClosingSpeed();
            });

        EXPECT_EQ(calls, 1u);
        EXPECT_FLOAT_EQ(closing_speed, 5.0f);
        EXPECT_NEAR(body.getVelocity().y, 0.0f, 0.001f);
    }

    TEST(CycloneCollision, ObserverIsNotCalledWithoutContacts)
    {
        cyclone::ContactResolver resolver{ 100 };
        unsigned calls = 0;

        resolver.resolveContacts(nullptr, 0, 1.0f / 60.0f,
            [&](const cyclone::Contact*, unsigned)
            {
                ++calls;
            });

        EXPECT_EQ(calls, 0u);
    }

    TEST(CycloneCollision, ResolverWorksWithoutObserver)
    {
        cyclone::RigidBody body{};
        InitializeResolverBody(body);

        cyclone::Contact contact{};
        InitializeResolverContact(contact, body);

        cyclone::ContactResolver resolver{ 100 };
        resolver.resolveContacts(&contact, 1, 1.0f / 60.0f);

        EXPECT_NEAR(body.getVelocity().y, 0.0f, 0.001f);
    }

    TEST(CycloneCollision, ObserverReceivesAllPreparedContacts)
    {
        cyclone::RigidBody first{};
        cyclone::RigidBody second{};
        InitializeResolverBody(first);
        InitializeResolverBody(second, 2.0f, 8.0f);

        cyclone::Contact contacts[2]{};
        InitializeResolverContact(contacts[0], first);
        InitializeResolverContact(contacts[1], second);

        cyclone::ContactResolver resolver{ 100 };
        unsigned calls = 0;

        resolver.resolveContacts(contacts, 2, 1.0f / 60.0f,
            [&](const cyclone::Contact* _contacts, unsigned _count)
            {
                ++calls;
                ASSERT_EQ(_count, 2u);
                EXPECT_FLOAT_EQ(_contacts[0].getClosingSpeed(), 5.0f);
                EXPECT_FLOAT_EQ(_contacts[1].getClosingSpeed(), 8.0f);
            });

        EXPECT_EQ(calls, 1u);
        EXPECT_NEAR(first.getVelocity().y, 0.0f, 0.001f);
        EXPECT_NEAR(second.getVelocity().y, 0.0f, 0.001f);
    }
}