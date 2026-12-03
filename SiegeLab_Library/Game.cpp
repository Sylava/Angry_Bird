// Implements the main game loop and gameplay integration.


#include "Game.h"

#include "cyclone/collide_fine.h"
#include "raylib.h"

#include "entity_id.h"
#include "game_entity.h"
#include "input_snapshot.h"
#include "shot_settings.h"
#include "trajectory_obstacle.h"
#include "trajectory_result.h"
#include "trajectory_settings.h"
#include "block.h"

namespace siege_lab
{
    Game::Game()
        : m_camera({ 0, 1, 0 }, 0, 30, 10),
        m_launcher({ -8, 1, 0 }, 0, 30, 16)
    {
        m_camera_manager.SetController(&m_camera);

        cyclone::CollisionPlane ground;
        ground.direction = cyclone::Vector3(0.0f, 1.0f, 0.0f);
        ground.offset = 0.0f;

        m_physics_world.RegisterPlane(ground);

        m_level_entities = m_level_builder.BuildPillarCube(
            m_scene_objects, m_physics_world);
    }

    void Game::Run()
    {
        InitWindow(1280, 720, "SiegeLab");
        SetTargetFPS(60);

        while (!WindowShouldClose())
        {
            Update();
            Draw();
        }

        CloseWindow();
    }

    void Game::Update()
    {
        float dt = GetFrameTime();
        InputSnapshot input = m_input_controller.Capture();


        if (input.switch_camera)
        {
            SwitchCamera();
        }
        m_camera_manager.Update(input, dt);
        m_launcher.Update(input, dt);

        EntityId id = m_shot_controller.Update(
            input, m_launcher.GetShotSettings(), m_scene_objects);

        RegisterEntity(id);

        m_fixed_timestep.Update(
            dt,
            [this](float _dt)
            {
                m_physics_world.Step(_dt);
            });
    }

    void Game::DrawEntities()
    {
        m_scene_objects.ForEach(
            [](GameEntity& _entity)
            {
                _entity.Draw();
            });
    }

    void Game::Draw()
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(m_camera_manager.GetCamera());

        DrawLauncher();
        DrawGrid(20, 1.0f);
       

        DrawEntities();
        DrawTrajectory();

        EndMode3D();

        DrawHud();
        DrawFPS(10, 10);

        EndDrawing();
    }

    void Game::DrawLauncher() const
    {
        ShotSettings settings = m_launcher.GetShotSettings();

        DrawSphere(settings.origin, 0.2f, DARKGRAY);

        Vector3 aim_end =
        {
          settings.origin.x + settings.direction.x * 3.0f,
          settings.origin.y + settings.direction.y * 3.0f,
          settings.origin.z + settings.direction.z * 3.0f
        };

        DrawLine3D(settings.origin, aim_end, RED);
        DrawSphere(aim_end, 0.08f, RED);
    }

    void Game::DrawTrajectory()
    {
        const ShotSettings shot = m_launcher.GetShotSettings();

        TrajectorySettings settings =
            m_trajectory_settings_builder.Build(shot);

        AddTrajectoryObstacle(settings, m_level_entities.pillar_id);
        AddTrajectoryObstacle(settings, m_level_entities.cube_id);

        const TrajectoryResult result =
            m_trajectory_predictor.Predict(settings);

        m_trajectory_predictor.Draw(result);
    }

    void Game::DrawHud() const
    {
        DrawLauncherHud();
        DrawGameHud();
        DrawText(
            m_free_camera_active
            ? "Camera: Free (C)"
            : "Camera: Orbit (C)",
            10, 190, 20, BLACK);
    }

    void Game::DrawLauncherHud() const
    {
        ShotSettings settings = m_launcher.GetShotSettings();

        DrawText(TextFormat("Yaw: %.1f", m_launcher.GetYaw()),
            10, 40, 20, BLACK);

        DrawText(TextFormat("Pitch: %.1f", m_launcher.GetPitch()),
            10, 65, 20, BLACK);

        DrawText(TextFormat("Speed: %.1f m/s", m_launcher.GetSpeed()),
            10, 90, 20, BLACK);

        DrawText(
            settings.projectile_kind == ProjectileKind::kStandard
            ? "Projectile: Standard" : "Projectile: Heavy",
            10, 115, 20, BLACK);
    }

    void Game::DrawGameHud() const
    {
        DrawText(TextFormat("Ammo: %d", m_shot_controller.GetAmmo()),
            10, 140, 20, BLACK);

        DrawText(TextFormat("Entities: %d",
            static_cast<int>(m_scene_objects.GetCount())),
            10, 165, 20, BLACK);
    }

    void Game::RegisterEntity(EntityId _id)
    {
        GameEntity* entity = m_scene_objects.Get(_id);

        if (entity == nullptr)
        {
            return;
        }

        entity->RegisterPhysics(m_physics_world, _id);
    }

    void Game::AddTrajectoryObstacle(
        TrajectorySettings& _settings, EntityId _id)
    {
        Block* block = static_cast<Block*>(m_scene_objects.Get(_id));

        if (block != nullptr)
        {
            _settings.obstacles.push_back(
                block->GetTrajectoryObstacle());
        }
    }
    void Game::SwitchCamera()
    {
        m_free_camera_active = !m_free_camera_active;

        if (m_free_camera_active)
        {
            m_camera_manager.SetController(&m_free_camera);
        }
        else
        {
            m_camera_manager.SetController(&m_camera);
        }
    }
}
