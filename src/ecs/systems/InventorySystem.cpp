//
// Created by Weckest on 2026-12-01.
//

#include "InventorySystem.h"

#include "ecs/World.h"

InventorySystem::InventorySystem(World &world) {
    world.getSystemManager().addOperation("inventory.get",
        [](ActionContext& context, World& world) {
            if (!context.hasParameter("player.name")) return -1;
            grpc::ClientContext clientContext;
            Id playerId;
            playerId.set_id(1);
            Inventory inventory;
            auto status = world.getGameService().GetInventoryForPlayer(&clientContext, playerId, &inventory);

            context.setParameter<Inventory>("inventory", inventory);
            return 1;
        }, {"player.name"}, {"inventory"});

    world.getSystemManager().addOperation("inventory.render",
        [](ActionContext& context, World& world) {
            if (!context.hasParameter("inventory")) return -1;

            Inventory inventory = *context.getParameter<Inventory>("inventory");

            capstone::render::RenderEvent renderEvent;
            renderEvent.set_type(capstone::render::RENDER_DISPLAY_INVENTORY);
            auto displayInventory = renderEvent.mutable_display_inventory();

            for (auto& ii : inventory.inventoryitems()) {
                auto item = displayInventory->add_loot();
                item->set_path(ii.item().assetpath());
                item->set_name(ii.item().name());
                item->set_count(ii.count());
            }

            world.getRenderService().SendEvent(renderEvent);
            return 1;
        }, {"inventory"});

    world.getSystemManager().addOperation("inventory.remove",
        [](ActionContext& context, World& world) {
            capstone::render::RenderEvent renderEvent;
            renderEvent.set_type(capstone::render::RENDER_REMOVE_INVENTORY);
            std::cout << "Removing Inventory" << std::endl;
            world.getRenderService().SendEvent(renderEvent);
            return 1;
        });
}
