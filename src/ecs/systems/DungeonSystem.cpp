//
// Created by Weckest on 2026-11-24.
//

#include "DungeonSystem.h"

#include "ecs/World.h"

DungeonSystem::DungeonSystem(World &world) {
    world.getSystemManager().addOperation("dungeon.get",
        [](ActionContext& context, World& world) {
            if (!context.hasParameter("selection")) return -1;

            context.setParameter("sceneName", context.getParameter<Dungeon>("selection")->name());
            context.setParameter("entity.tag", context.getParameter<Dungeon>("selection")->enemy().name());

            return 1;
        }, {"selection"}, {"sceneName", "entity.tag"});

    world.getSystemManager().addOperation("dungeons.pull",
        [](ActionContext& context, World& world) {
            grpc::ClientContext clientContext;
            Dungeons dungeons;
            world.getGameService().GetDungeons(&clientContext, {}, &dungeons);

            auto& listEntity = world.createEntity();
            auto& list = listEntity.addComponent<List>();

            for (auto& dungeon : dungeons.dungeons()) {
                std::cout << dungeon.loottable().levels().size() << std::endl;
                list.components.push_back(dungeon);
            }
            list.selectedIndex = 0;

            return 1;
        });
}
