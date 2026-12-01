#ifndef SIEGE_LAB_HEAVY_PROJECTILE_H_
#define SIEGE_LAB_HEAVY_PROJECTILE_H_

#include "projectile.h"

// Defines the heavy projectile and its physical properties.

namespace siege_lab
{
    class HeavyProjectile : public Projectile
    {
    protected:
        Color GetColor() const override;

    private:
        static constexpr float kMass = 2.0f;
        static constexpr float kRadius = 0.36f;

    public:
        HeavyProjectile();

        explicit HeavyProjectile(const ShotSettings& _settings);
        
    };
}

#endif  // SIEGE_LAB_HEAVY_PROJECTILE_H_