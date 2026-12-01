#ifndef SIEGE_LAB_SHOT_SETTINGS_H_
#define SIEGE_LAB_SHOT_SETTINGS_H_

#include "raylib.h"

// Defines projectile types and the parameters required for a shot.

namespace siege_lab
{
    enum class ProjectileKind
    {
        kStandard,
        kHeavy
    };

    struct ShotSettings
    {
        Vector3 origin;
        Vector3 direction;
        float speed;
        ProjectileKind projectile_kind;
    };
}

#endif