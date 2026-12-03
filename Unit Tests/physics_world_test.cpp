#include <algorithm>

#include "pch.h"
#include "gtest/gtest.h"
#include "physics_world.h"
#include "scene_objects.h"
#include "standard_projectile.h"
#include "collision_event_generator.h"
#include "collision_listener.h"

namespace siege_lab
{
    class RecordingCollisionListener : public ICollisionListener
    {
    public:
        std::vector<CollisionEvent> events;

        void OnCollision(const CollisionEvent& _event) override
        {
            events.push_back(_event);
        }
    };

    ////////////////// FUNCTIONS ////////////////////////

    bool HasContactBetween(
        const std::vector<ContactSnapshot>& _snapshots,
        EntityId _first,
        EntityId _second)
    {
        const auto matches = [](EntityId _a, EntityId _b)
            {
                return _a.slot == _b.slot
                    && _a.generation == _b.generation;
            };

        return std::any_of(_snapshots.begin(), _snapshots.end(),
            [&](const ContactSnapshot& _snapshot)
            {
                return (matches(_snapshot.first, _first)
                    && matches(_snapshot.second, _second))
                    || (matches(_snapshot.first, _second)
                        && matches(_snapshot.second, _first));
            });
    }

    void InitializeFallingProjectile(StandardProjectile& _projectile)
    {
        cyclone::RigidBody& body = _projectile.GetBody();

        body.setPosition(0.0f, 20.0f, 0.0f);
        body.setVelocity(0.0f, 0.0f, 0.0f);
        body.setAcceleration(0.0f, -9.81f, 0.0f);
        body.setDamping(1.0f, 1.0f);
        body.setCanSleep(false);
        body.setAwake(true);
        body.calculateDerivedData();

        _projectile.GetSphere().calculateInternals();
    }

    void ExpectSameVector(
        const cyclone::Vector3& _actual,
        const cyclone::Vector3& _expected)
    {
        constexpr float kTolerance = 0.0001f;

        EXPECT_NEAR(_actual.x, _expected.x, kTolerance);
        EXPECT_NEAR(_actual.y, _expected.y, kTolerance);
        EXPECT_NEAR(_actual.z, _expected.z, kTolerance);
    }

    void InitializeGroundContact(StandardProjectile& _projectile)
    {
        cyclone::RigidBody& body = _projectile.GetBody();

        body.setPosition(0.0f, 0.45f, 0.0f);
        body.setVelocity(0.0f, 0.0f, 0.0f);
        body.setAcceleration(0.0f, 0.0f, 0.0f);
        body.setCanSleep(false);
        body.setAwake(true);
        body.calculateDerivedData();

        _projectile.GetSphere().radius = 0.5f;
        _projectile.GetSphere().calculateInternals();
    }

    void InitializeImpactSphere(
        StandardProjectile& _projectile,
        const cyclone::Vector3& _position,
        const cyclone::Vector3& _velocity)
    {
        cyclone::RigidBody& body = _projectile.GetBody();

        body.setPosition(_position);
        body.setVelocity(_velocity);
        body.setRotation(0.0f, 0.0f, 0.0f);
        body.setAcceleration(0.0f, 0.0f, 0.0f);
        body.setDamping(1.0f, 1.0f);
        body.setCanSleep(false);
        body.setAwake(true);
        body.calculateDerivedData();

        _projectile.GetSphere().radius = 0.5f;
        _projectile.GetSphere().calculateInternals();
    }

    void InitializeTowerBody(
        cyclone::RigidBody& _body,
        float _mass,
        float _height,
        const cyclone::Vector3& _half_size)
    {
        _body.setMass(_mass);

        cyclone::Matrix3 inertia{};
        inertia.setBlockInertiaTensor(_half_size, _mass);

        _body.setInertiaTensor(inertia);
        _body.setPosition(0.0f, _height, 0.0f);
        _body.setOrientation(1.0f, 0.0f, 0.0f, 0.0f);
        _body.setVelocity(0.0f, 0.0f, 0.0f);
        _body.setRotation(0.0f, 0.0f, 0.0f);
        _body.setAcceleration(0.0f, -9.81f, 0.0f);
        _body.setDamping(0.98f, 0.85f);
        _body.setCanSleep(false);
        _body.setAwake(true);
        _body.calculateDerivedData();
    }

    void InitializeTowerBox(
        cyclone::CollisionBox& _box,
        cyclone::RigidBody& _body,
        const cyclone::Vector3& _half_size)
    {
        _box.body = &_body;
        _box.halfSize = _half_size;
        _box.offset = cyclone::Matrix4{};
        _box.calculateInternals();
    }

    void RegisterRestingTower(
        PhysicsWorld& _world,
        cyclone::RigidBody& _pillar,
        cyclone::CollisionBox& _pillar_box,
        cyclone::RigidBody& _cube,
        cyclone::CollisionBox& _cube_box)
    {
        const cyclone::Vector3 pillar_size(0.5f, 1.5f, 0.5f);
        const cyclone::Vector3 cube_size(0.5f, 0.5f, 0.5f);

        InitializeTowerBody(_pillar, 3.0f, 1.5f, pillar_size);
        InitializeTowerBody(_cube, 1.5f, 3.5f, cube_size);

        InitializeTowerBox(_pillar_box, _pillar, pillar_size);
        InitializeTowerBox(_cube_box, _cube, cube_size);

        _world.RegisterBox({ 1, 1 }, _pillar, _pillar_box);
        _world.RegisterBox({ 2, 1 }, _cube, _cube_box);

        cyclone::CollisionPlane ground{};
        ground.direction = { 0.0f, 1.0f, 0.0f };
        ground.offset = 0.0f;

        _world.RegisterPlane(ground);
    }



    ////////////////// TESTS ////////////////////////



    TEST(PhysicsWorld, RegisterBorrowsObject)
    {
        SceneObjects<1> scene;
        PhysicsWorld world;

        const EntityId id =
            scene.CreateEntity<StandardProjectile>();

        GameEntity* entity = scene.Get(id);
        ASSERT_NE(entity, nullptr);

        StandardProjectile* projectile =
            static_cast<StandardProjectile*>(entity);

        cyclone::RigidBody* body = &projectile->GetBody();

        EXPECT_EQ(world.GetRegistrationCount(), 0u);

        world.RegisterSphere(id, *body, projectile->GetSphere());

        EXPECT_EQ(world.GetRegistrationCount(), 1u);

        world.UnregisterObject(id);

        EXPECT_EQ(world.GetRegistrationCount(), 0u);
        ASSERT_EQ(scene.Get(id), entity);
        EXPECT_EQ(&scene.Get(id)->GetBody(), body);
        EXPECT_EQ(scene.GetCount(), 1u);
    }

    TEST(PhysicsWorld, StepUsesCyclone)
    {
        PhysicsWorld world;
        StandardProjectile simulated;
        StandardProjectile reference;

        InitializeFallingProjectile(simulated);
        InitializeFallingProjectile(reference);

        world.RegisterSphere(
            { 0, 1 }, simulated.GetBody(), simulated.GetSphere());

        constexpr float kFixedDt = 1.0f / 60.0f;

        for (int i = 0; i < 60; ++i)
        {
            world.Step(kFixedDt);
            reference.GetBody().integrate(kFixedDt);
            reference.GetSphere().calculateInternals();
        }

        ExpectSameVector(simulated.GetBody().getPosition(),
            reference.GetBody().getPosition());
        ExpectSameVector(simulated.GetBody().getVelocity(),
            reference.GetBody().getVelocity());
        EXPECT_NEAR(simulated.GetBody().getVelocity().y,
            -9.81f, 0.0001f);
    }

    TEST(PhysicsWorld, RegisteredColliderIsUsed)
    {
        PhysicsWorld world;
        StandardProjectile projectile;

        InitializeGroundContact(projectile);

        cyclone::CollisionPlane ground;
        ground.direction = cyclone::Vector3(0.0f, 1.0f, 0.0f);
        ground.offset = 0.0f;

        const EntityId id{ 0, 1 };
        constexpr float kFixedDt = 1.0f / 60.0f;

        world.RegisterSphere(
            id, projectile.GetBody(), projectile.GetSphere());
        world.RegisterPlane(ground);

        world.Step(kFixedDt);

        EXPECT_GE(world.GetContactCount(), 1u);

        world.UnregisterObject(id);
        world.Step(kFixedDt);

        EXPECT_EQ(world.GetContactCount(), 0u);
    }

    TEST(PhysicsWorld, NoDoubleIntegrationAfterMerge)
    {
        StandardProjectile projectile;
        InitializeFallingProjectile(projectile);

        cyclone::RigidBody& body = projectile.GetBody();
        body.setPosition(0.0f, 10.0f, 0.0f);
        body.setVelocity(1.0f, 0.0f, 0.0f);
        body.setAcceleration(0.0f, 0.0f, 0.0f);
        body.calculateDerivedData();

        PhysicsWorld world;
        world.RegisterSphere(
            { 0, 1 }, body, projectile.GetSphere());

        constexpr float kFixedDt = 1.0f / 60.0f;

        for (int i = 0; i < 60; ++i)
        {
            world.Step(kFixedDt);
        }

        EXPECT_NEAR(body.getPosition().x, 1.0f, 0.001f);
    }

    TEST(PhysicsWorld, UnregisterBeforeDeletion)
    {
        SceneObjects<1> scene;
        PhysicsWorld world;

        const EntityId id = scene.CreateEntity<StandardProjectile>();

        GameEntity* entity = scene.Get(id);
        ASSERT_NE(entity, nullptr);

        StandardProjectile* projectile =
            static_cast<StandardProjectile*>(entity);

        InitializeGroundContact(*projectile);

        cyclone::CollisionPlane ground;
        ground.direction = cyclone::Vector3(0.0f, 1.0f, 0.0f);
        ground.offset = 0.0f;

        world.RegisterPlane(ground);
        world.RegisterSphere(
            id, projectile->GetBody(), projectile->GetSphere());

        world.Step(1.0f / 60.0f);

        ASSERT_GE(world.GetContactCount(), 1u);
        ASSERT_TRUE(scene.RequestRemoval(id));

        world.UnregisterObject(id);
        scene.FlushRemovals();

        EXPECT_EQ(world.GetRegistrationCount(), 0u);
        EXPECT_EQ(scene.Get(id), nullptr);

        world.Step(1.0f / 60.0f);

        EXPECT_EQ(world.GetContactCount(), 0u);
    }

    TEST(CollisionEvent, GroundHasNoBodyPointer)
    {
        StandardProjectile projectile;
        PhysicsWorld world;

        InitializeGroundContact(projectile);

        cyclone::RigidBody& body = projectile.GetBody();
        body.setVelocity(0.0f, -3.0f, 0.0f);
        body.setDamping(1.0f, 1.0f);

        world.RegisterSphere(
            { 4, 2 }, body, projectile.GetSphere());

        cyclone::CollisionPlane ground{};
        ground.direction = { 0.0f, 1.0f, 0.0f };
        ground.offset = 0.0f;

        world.RegisterPlane(ground);
        world.Step(1.0f / 60.0f);

        CollisionEventGenerator generator;

        const auto events = generator.Generate(
            world.GetContactSnapshots(), 1, true);

        ASSERT_EQ(events.size(), 1u);
        EXPECT_EQ(events[0].type, CollisionEventType::kEnter);
        EXPECT_EQ(events[0].first.slot, 4);
        EXPECT_EQ(events[0].first.generation, 2u);
        EXPECT_EQ(events[0].second.slot, kWorldGround.slot);
        EXPECT_EQ(events[0].second.generation, kWorldGround.generation);
        EXPECT_NEAR(events[0].impact_speed, 3.0f, 0.001f);
    }

    TEST(CollisionEvent, RealCycloneContactIsPublished)
    {
        StandardProjectile first;
        StandardProjectile second;
        PhysicsWorld world;

        InitializeImpactSphere(
            first, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 2.0f });

        InitializeImpactSphere(
            second, { 0.0f, 1.0f, 0.8f }, { 0.0f, 0.0f, -1.0f });

        world.RegisterSphere(
            { 1, 1 }, first.GetBody(), first.GetSphere());

        world.RegisterSphere(
            { 2, 1 }, second.GetBody(), second.GetSphere());

        RecordingCollisionListener listener;
        const auto token = world.GetCollisionEventDispatcher().Subscribe(listener);
        world.Step(1.0f / 60.0f);

        EXPECT_GE(world.GetContactCount(), 1u);

        const auto& events = world.GetCollisionEvents();

        ASSERT_EQ(events.size(), 1u);
        EXPECT_EQ(events[0].type, CollisionEventType::kEnter);
        EXPECT_NEAR(events[0].impact_speed, 3.0f, 0.01f);
        ASSERT_EQ(listener.events.size(), 1u);
        EXPECT_EQ(listener.events[0].type, CollisionEventType::kEnter);
        EXPECT_NEAR(listener.events[0].impact_speed, 3.0f, 0.01f);

        world.GetCollisionEventDispatcher().Unsubscribe(token);
    }

    TEST(CollisionEvent, RealRestingTowerDoesNotSpam)
    {
        cyclone::RigidBody pillar;
        cyclone::RigidBody cube;
        cyclone::CollisionBox pillar_box;
        cyclone::CollisionBox cube_box;
        PhysicsWorld world;

        RegisterRestingTower(
            world, pillar, pillar_box, cube, cube_box);

        constexpr float kFixedDt = 1.0f / 60.0f;

        for (int i = 0; i < 180; ++i)
        {
            world.Step(kFixedDt);
        }

        world.ResetCollisionHistory();

        for (int i = 0; i < 600; ++i)
        {
            world.Step(kFixedDt);

            EXPECT_TRUE(world.GetCollisionEvents().empty());
            EXPECT_GE(world.GetContactCount(), 2u);

            const auto& snapshots = world.GetContactSnapshots();

            EXPECT_TRUE(HasContactBetween(
                snapshots, { 1, 1 }, kWorldGround));

            EXPECT_TRUE(HasContactBetween(
                snapshots, { 1, 1 }, { 2, 1 }));
        }
    }

}  // namespace siege_lab