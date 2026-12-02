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
        body.setPosition(0.0f, 0.5f, 0.0f);
        body.setVelocity(0.0f, -5.0f, 0.0f);
        body.setRotation(0.0f, 0.0f, 0.0f);
        body.setAcceleration(0.0f, 0.0f, 0.0f);
        body.calculateDerivedData();

        TestContact contact{};
        contact.setBodyData(&body, nullptr, 0.5f, 0.0f);
        contact.contactPoint = cyclone::Vector3(0.0f, 0.0f, 0.0f);
        contact.contactNormal = cyclone::Vector3(0.0f, 1.0f, 0.0f);
        contact.penetration = 0.0f;

        contact.Prepare(1.0f / 60.0f);

        EXPECT_FLOAT_EQ(contact.getClosingSpeed(), 5.0f);
    }
}