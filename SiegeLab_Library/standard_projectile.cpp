#include "standard_projectile.h"

// Initializes the standard projectile and defines its color.

namespace siege_lab
{
    StandardProjectile::StandardProjectile()
    {
        ConfigurePhysics(kMass, kRadius);
    }

    StandardProjectile::StandardProjectile(
        const ShotSettings& _settings)
        : StandardProjectile()
    {
        Fire(_settings);
    }

    Color StandardProjectile::GetColor() const
    {
        return RED;
    }
}