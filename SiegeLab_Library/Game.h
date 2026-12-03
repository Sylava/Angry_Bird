#ifndef SIEGE_LAB_GAME_H_
#define SIEGE_LAB_GAME_H_

#include <cstddef>

#include "camera_manager.h"
#include "entity_id.h"
#include "fixed_timestep.h"
#include "input_controller.h"
#include "launcher.h"
#include "level_builder.h"
#include "orbit_camera.h"
#include "physics_world.h"
#include "scene_objects.h"
#include "shot_controller.h"
#include "trajectory_predictor.h"
#include "trajectory_settings_builder.h"
#include "trajectory_settings.h"
#include "free_camera.h"

namespace siege_lab
{
    class Game
    {
    public:
        Game();
        void Run();

    private:
        static constexpr int kInitialAmmo = 5;
        static constexpr std::size_t kSceneCapacity = 32;
        FreeCamera m_free_camera{ { 0, 6, 12 }, -90, -20 };
        bool m_free_camera_active = false;


        OrbitCamera m_camera;
        CameraManager m_camera_manager;
        InputController m_input_controller;
        Launcher m_launcher;

        SceneObjects<kSceneCapacity> m_scene_objects;
        PhysicsWorld m_physics_world;
        FixedTimestep m_fixed_timestep;
        ShotController m_shot_controller{ kInitialAmmo };
        LevelBuilder m_level_builder;
        LevelEntities m_level_entities{};

        TrajectorySettingsBuilder m_trajectory_settings_builder;
        TrajectoryPredictor m_trajectory_predictor;

        void Update();
        void Draw();
        void DrawEntities();
        void DrawLauncher() const;
        void DrawTrajectory();
        void DrawHud() const;
        void DrawLauncherHud() const;
        void DrawGameHud() const;
        void RegisterEntity(EntityId _id);
        void AddTrajectoryObstacle(
            TrajectorySettings& _settings, EntityId _id);
        void SwitchCamera();
    };
}

#endif  // SIEGE_LAB_GAME_H_