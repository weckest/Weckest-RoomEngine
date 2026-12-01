//
// Created by Weckest on 2026-11-30.
//

#include "LootSystem.h"

#include "ecs/World.h"

LootSystem::LootSystem(World &world) {
    // 1. Obtain a random seed from the hardware
    std::random_device rd;

    // 2. Initialize the standard Mersenne Twister engine with the seed
    std::mt19937 gen(rd());

    world.getSystemManager().addOperation("loot.load",
        [](ActionContext& context, World& world) {
            for (auto& e : world.getEntities()) {
                if (e->hasComponent<Dungeon>()) {
                    auto& dungeon = e->getComponent<Dungeon>();
                    context.setParameter<LootTable>("lootTable", dungeon.loottable());
                    return 1;
                }
            }
            return -1;
        }, {}, {"lootTable"});

    world.getSystemManager().addOperation("loot.generate",
        [&rd, *this](ActionContext& context, World& world) {
            if (!context.hasParameter("lootTable")) return -1;
            auto lootTable = context.getParameter<LootTable>("lootTable");
            std::cout << "Generating Loot" << std::endl;
            Items loot;
            std::mt19937 gen(rd());
            std::vector<RarityLevel> rarities;

            for (auto& level : lootTable->levels()) {
                if (level.chance() < 1 || level.chance() > 100) continue;
                for (int i = 0; i < level.chance(); i++) {
                    rarities.push_back(level);
                }
            }

            std::cout << "added loot levels" << std::endl;

            int lootToDrop = generateRandomNumber(gen, lootTable->count() - lootTable->variance(), lootTable->count() + lootTable->variance());

            std::cout << "generated random loot amount" << std::endl;

            for (int i = 0; i < lootToDrop; i++) {
                int chosenRarity = generateRandomNumber(gen, 1, rarities.size() - 1);
                auto rarity = rarities[chosenRarity];
                std::vector<Item> items;

                std::cout << "gening loot" << std::endl;

                for (auto itemChance : rarity.itemchance()) {
                    if (itemChance.chance() < 1 || itemChance.chance() > 100) continue;
                    for (int j = 0; j < itemChance.chance(); j++) {
                        items.push_back(itemChance.item());
                    }
                }

                std::cout << "Choosing item" << std::endl;

                int chosenItem = generateRandomNumber(gen, 1, items.size() - 1);
                loot.add_items()->CopyFrom(items[chosenItem]);
            }

            for (Item item : loot.items()) {
                std::cout << item.name() << std::endl;
            }

            std::cout << "generated loot to drop" << std::endl;

            context.setParameter<Items>("loot", loot);
            return 1;
        }, {"lootTable"}, {"loot"});

    world.getSystemManager().addOperation("loot.render",
        [](ActionContext& context, World& world) {
            if (!context.hasParameter("loot")) return -1;
            auto loot = context.getParameter<Items>("loot");

            std::cout << "Rendering Loot" << std::endl;
            capstone::render::RenderEvent renderEvent;
            renderEvent.set_type(capstone::render::RENDER_DISPLAY_LOOT);
            auto displayLoot = renderEvent.mutable_display_loot();

            std::cout << "Made objects" << std::endl;

            for (auto item : loot->items()) {
                bool alreadyDone = false;
                for (capstone::render::Loot i : displayLoot->loot()) {
                    if (i.name() == item.name()) {
                        alreadyDone = true;
                        break;
                    }
                }
                if (alreadyDone) continue;

                auto lootItem = displayLoot->add_loot();
                lootItem->set_name(item.name());
                lootItem->set_path(item.assetpath());
                int count = 0;
                for (auto i : loot->items()) {
                    if (i.name() == item.name()) {
                        count++;
                    }
                }
                lootItem->set_count(count);
            }

            std::cout << "Sending Render Event" << std::endl;

            world.getRenderService().SendEvent(renderEvent);

            std::cout << "Done" << std::endl;

            return 1;
        }, {"loot"});

    world.getSystemManager().addOperation("loot.save",
        [](ActionContext& context, World& world) {
            if (!context.hasParameter("loot")) return -1;
            grpc::ClientContext clientContext;
            PlayerItemsRequest request;
            Empty reply;
            request.mutable_id()->set_id(1);
            request.mutable_items()->CopyFrom(*context.getParameter<Items>("loot"));
            auto status = world.getGameService().GiveItemsToPlayer(&clientContext, request, &reply);
            return 1;
        }, {"loot"});
}

int LootSystem::generateRandomNumber(std::mt19937 &gen, int min, int max) const {
    std::uniform_int_distribution<> distr(min, max);
    return distr(gen);
}
