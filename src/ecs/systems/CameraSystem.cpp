//
// Created by Weckest on 2026-11-30.
//

#include "CameraSystem.h"

#include "ecs/World.h"

CameraSystem::CameraSystem(World &world) {
    world.getSystemManager().addOperation("camera.move",
        [](ActionContext& context, World& world) {
            if (!context.hasParameter("x") || !context.hasParameter("y") || !context.hasParameter("z") ||
                !context.hasParameter("yaw") || !context.hasParameter("pitch") || !context.hasParameter("roll") ||
                !context.hasParameter("time")) {
                return -1;
            }

            capstone::render::RenderEvent renderEvent;
            renderEvent.set_type(capstone::render::RENDER_MOVE_CAMERA);
            auto moveCamera = renderEvent.mutable_move_camera();
            moveCamera->set_x(std::stof(*context.getParameter<std::string>("x")));
            moveCamera->set_y(std::stof(*context.getParameter<std::string>("y")));
            moveCamera->set_z(std::stof(*context.getParameter<std::string>("z")));
            moveCamera->set_yaw(std::stof(*context.getParameter<std::string>("yaw")));
            moveCamera->set_pitch(std::stof(*context.getParameter<std::string>("pitch")));
            moveCamera->set_roll(std::stof(*context.getParameter<std::string>("roll")));
            moveCamera->set_time(std::stof(*context.getParameter<std::string>("time")));

            world.getRenderService().SendEvent(renderEvent);

            return 1;
        }, {"x", "y", "z", "yaw", "pitch", "roll", "time"});
}
