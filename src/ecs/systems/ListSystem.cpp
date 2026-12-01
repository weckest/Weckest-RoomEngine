//
// Created by Weckest on 2026-11-24.
//

#include "ListSystem.h"

#include "ecs/World.h"
#include <variant>
#include <type_traits>

ListSystem::ListSystem(World &world) {
    world.getSystemManager().addOperation("list.up",
        [](ActionContext& context, World& world) {
            auto& entities = world.getEntities();

            for (auto& entity : entities) {
                if (entity->hasComponent<List>()) {
                    auto& list = entity->getComponent<List>();

                    if (list.selectedIndex > 0) {
                        list.selectedIndex--;
                    }
                }
            }

            return 1;
        });

    world.getSystemManager().addOperation("list.down",
        [](ActionContext& context, World& world) {
            auto& entities = world.getEntities();

            for (auto& entity : entities) {
                if (entity->hasComponent<List>()) {
                    auto& list = entity->getComponent<List>();

                    if (list.selectedIndex < list.components.size() - 1) {
                        list.selectedIndex++;
                    }
                }
            }

            return 1;
        });

    world.getSystemManager().addOperation("list.update",
        [](ActionContext& context, World& world) {
            auto& entities = world.getEntities();

            for (auto& entity : entities) {
                if (entity->hasComponent<List>()) {
                    auto& list = entity->getComponent<List>();

                    capstone::render::RenderEvent renderEvent;
                    renderEvent.set_type(capstone::render::RENDER_UPDATE_LIST);
                    auto updateList = renderEvent.mutable_update_list();

                    auto names = updateList->mutable_names();
                    for (int i = 0; i < list.components.size(); i++) {
                        std::visit([&names, &updateList, i, list](auto& item) {
                            using T = std::decay_t<decltype(item)>;

                            if constexpr (std::is_same_v<T, Dungeon>) {
                                names->Add(std::string(item.name()));
                                if (i == list.selectedIndex) {
                                    updateList->set_enemy_name(item.enemy().name());
                                }
                            }
                        }, list.components[i]);
                    }
                    updateList->set_selected_index(list.selectedIndex);
                    world.getRenderService().SendEvent(renderEvent);
                }
            }
            return 1;
        });

    world.getSystemManager().addOperation("list.select",
        [](ActionContext& context, World& world) {
            auto& entities = world.getEntities();
            for (auto& entity : entities) {
                if (entity->hasComponent<List>()) {
                    auto& list = entity->getComponent<List>();

                        std::visit([&context, &entity](auto& item) {
                            using T = std::decay_t<decltype(item)>;

                            if constexpr (std::is_same_v<T, Dungeon>) {
                                context.setParameter<Dungeon>("selection", item);
                                entity->deactivateComponent<List>();
                                auto& dungeon = entity->addComponent<Dungeon>(item);
                            }
                        }, list.components[list.selectedIndex]);
                }
            }
            return 1;
        }, {}, {"selection"});

    world.getSystemManager().addOperation("list.remove",
        [](ActionContext& context, World& world) {
            for (auto& e : world.getEntities()) {
                if (e->hasComponent<List>()) {
                    e->destroy();

                    capstone::render::RenderEvent renderEvent;
                    renderEvent.set_type(capstone::render::RENDER_REMOVE_LIST);
                    world.getRenderService().SendEvent(renderEvent);

                    return 1;
                }
            }
            return 1;
        });
}
