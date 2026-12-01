//
// Created by Weckest on 2026-11-30.
//

#include "PlayerSystem.h"

#include "ecs/World.h"

PlayerSystem::PlayerSystem(World &world) {
    world.getSystemManager().addOperation("player.reset",
        [](ActionContext& context, World& world) {
            for (auto& entity : world.getEntities()) {
                if (entity->hasComponent<Health>() && entity->hasComponent<Player>()) {
                    auto& playerHealth = entity->getComponent<Health>();
                    playerHealth.health = 100;
                }
            }
            return 1;
        });
}
