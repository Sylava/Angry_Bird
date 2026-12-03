// Defines the base projectile class with a spherical collider.

#ifndef SIEGE_LAB_PROJECTILE_H_
#define SIEGE_LAB_PROJECTILE_H_

#include "cyclone/collide_fine.h"
#include "raylib.h"

#include "entity_id.h"
#include "game_entity.h"
#include "physics_world.h"
#include "shot_settings.h"

namespace siege_lab
{
    class Projectile : public GameEntity
    {
    protected:
        void ConfigurePhysics(float _mass, float _radius);
        virtual Color GetColor() const = 0;

    private:
        cyclone::CollisionSphere m_sphere{};
        void ConfigureInertia(float _mass, float _radius);
        void InitializeBody();

    public:
        Projectile();

        cyclone::CollisionSphere& GetSphere();

        void Draw() override;

        void Fire(const ShotSettings& _settings);

        void RegisterPhysics(PhysicsWorld& _world, EntityId _id) override;
    };
}

#endif  // SIEGE_LAB_PROJECTILE_H_