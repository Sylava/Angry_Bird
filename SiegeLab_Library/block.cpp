// Implements the base block class.

#include "block.h"
#include "raymath.h"
#include "rlgl.h"

namespace siege_lab
{
    void Block::ConfigurePhysics(float _mass, Vector3 _size)
    {
        GetBody().setMass(_mass);

        m_box.halfSize = cyclone::Vector3(
            _size.x * 0.5f,
            _size.y * 0.5f,
            _size.z * 0.5f);

        ConfigureInertia(_mass, _size);
        InitializeBody();

        m_box.calculateInternals();
    }

    void Block::ConfigureInertia(float _mass, Vector3 _size)
    {
        float x_squared = _size.x * _size.x;
        float y_squared = _size.y * _size.y;
        float z_squared = _size.z * _size.z;

        float factor = _mass / 12.0f;

        cyclone::Matrix3 tensor;

        tensor.setDiagonal(
            factor * (y_squared + z_squared),
            factor * (x_squared + z_squared),
            factor * (x_squared + y_squared));

        GetBody().setInertiaTensor(tensor);
    }

    void Block::InitializeBody()
    {
        cyclone::RigidBody& body = GetBody();

        body.setPosition(0.0f, 0.0f, 0.0f);
        body.setOrientation(1.0f, 0.0f, 0.0f, 0.0f);
        body.setVelocity(0.0f, 0.0f, 0.0f);
        body.setRotation(0.0f, 0.0f, 0.0f);

        body.setAcceleration(0.0f, -9.81f, 0.0f);
        body.setDamping(0.98f, 0.85f);

        body.clearAccumulators();
        body.setCanSleep(true);
        body.setAwake(true);

        body.calculateDerivedData();
    }

    Block::Block()
    {
        m_box.body = &GetBody();
    }

    cyclone::CollisionBox& Block::GetBox()
    {
        return m_box;
    }

    void Block::RegisterPhysics(PhysicsWorld& _world, EntityId _id)
    {
        _world.RegisterBox(_id, GetBody(), m_box);
    }

    void Block::Draw()
    {
        cyclone::Vector3 position = GetBody().getPosition();
        cyclone::Quaternion orientation = GetBody().getOrientation();

        Quaternion rotation = {
            orientation.i, orientation.j,
            orientation.k, orientation.r
        };

        Vector3 axis{};
        float angle = 0.0f;

        QuaternionToAxisAngle(rotation, &axis, &angle);

        rlPushMatrix();
        rlTranslatef(position.x, position.y, position.z);
        rlRotatef(angle * RAD2DEG, axis.x, axis.y, axis.z);

        DrawCube({ 0.0f, 0.0f, 0.0f },
            m_box.halfSize.x * 2.0f,
            m_box.halfSize.y * 2.0f,
            m_box.halfSize.z * 2.0f, GetColor());

        rlPopMatrix();
    }

    void Block::SetPosition(Vector3 _position)
    {
        cyclone::RigidBody& body = GetBody();

        body.setPosition(_position.x, _position.y, _position.z);
        body.calculateDerivedData();

        m_box.calculateInternals();
    }

    TrajectoryObstacle Block::GetTrajectoryObstacle()
    {
        cyclone::Vector3 position = GetBody().getPosition();
        cyclone::Quaternion orientation = GetBody().getOrientation();

        TrajectoryObstacle obstacle{};

        obstacle.position =
        {
            static_cast<float>(position.x),
            static_cast<float>(position.y),
            static_cast<float>(position.z)
        };

        obstacle.half_size =
        {
            static_cast<float>(m_box.halfSize.x),
            static_cast<float>(m_box.halfSize.y),
            static_cast<float>(m_box.halfSize.z)
        };

        obstacle.orientation =
        {
            static_cast<float>(orientation.i),
            static_cast<float>(orientation.j),
            static_cast<float>(orientation.k),
            static_cast<float>(orientation.r)
        };

        return obstacle;
    }

}