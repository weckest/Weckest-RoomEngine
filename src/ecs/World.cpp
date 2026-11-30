//
// Created by Weckest on 2026-09-28.
//

#include "World.h"
#include <grpcpp/grpcpp.h>

World::World(TcpServer &tcpServer) : tcpServer(tcpServer) {
    renderService = new RenderServiceClient(grpc::CreateChannel("127.0.0.1:5002", grpc::InsecureChannelCredentials()));
    renderService->Connect();

    gameService = new weckest::game::GameService::Stub(grpc::CreateChannel("127.0.0.1:5097", grpc::InsecureChannelCredentials()));

    roomEngineService = new RoomEngineService(*this);
    roomEngineService->start();

    // roomEventManager.addRoomEvent("Example", {"Example.Requirement"}, {
    //     "context.switch"
    // }, {}, 0.0f, {
    //     {"context", "base"}
    // });


    RoomEvents roomEvents;
    grpc::ClientContext context;

    grpc::Status status = gameService->GetRoomEvents(&context, {}, &roomEvents);

    for (auto e : roomEvents.events()) {
        roomEventManager.addRoomEvent(&e);
        for (auto r : e.requirements()) {
            std::cout << " " << r.name() << std::endl;
        }
    }

    weckest::game::InputActionContexts inputActionContexts;

    grpc::ClientContext context2;
    status = gameService->GetInputActionContexts(&context2, {}, &inputActionContexts);
    if (status.ok()) {
        for (auto ia : inputActionContexts.contexts()) {
            actionManager.addActionContext(&ia);
        }
        actionManager.switchCurrentContext("menu");
    } else {
        std::cout << "Failed to get input action contexts: " << status.error_message() << std::endl;
    }
}

World::~World() {
    roomEngineService->stop();
    renderService->Disconnect();
}

void World::createModule(TcpConnection &connection, std::string deviceId) {

    for (auto& e : entities) {
        if (e->hasComponent<ModuleComponent>()) {
            auto& module = e->getComponent<ModuleComponent>();
            if (module.deviceId == deviceId) {
                return;
            }
        }
    }

    grpc::ClientContext context;
    weckest::game::Module moduleMessage;
    moduleMessage.set_deviceid(deviceId);
    moduleManager.addClientSocket(deviceId, connection.GetSocket());
    Empty empty;
    gameService->RegisterModule(&context, moduleMessage, &empty);

    auto& e = createEntity();

    auto& transform = e.addComponent<Transform>();
    auto& velocity = e.addComponent<Velocity>();

    velocity.speed = 1.0f;

    auto& enemy = e.addComponent<Enemy>();
    auto& eHealth = e.addComponent<Health>(100.0f, 15.0f);

    auto& eTag = e.addComponent<Tag>("skeleton_minion", false);
    auto& animations = e.addComponent<Animations>();
    animations.animations.insert({"damage", "Rig_Medium_General/Hit_A"});
    animations.animations.insert({"damageB", "Rig_Medium_General/Hit_B"});
    animations.animations.insert({"death", "Rig_Medium_General/Death_A"});
    animations.animations.insert({"death_pose", "Rig_Medium_General/Death_A_Pose"});
    animations.animations.insert({"attack", "Rig_Medium_General/Throw"});
    animations.animations.insert({"heal", "Rig_Medium_General/Use_Item"});
    animations.animations.insert({"idle", "Rig_Medium_General/Idle_A"});


    //Player
    auto& p = createEntity();

    auto& module = p.addComponent<ModuleComponent>(deviceId, &connection);
    auto& hardware = p.addComponent<Hardware>();
    hardware.lights.push_back({1, false});

    auto& list = p.addComponent<List>();
    Dungeon dungeon{};
    Enemy enemy1{};
    enemy1.set_name("Billy");
    dungeon.set_name("Dungeon 1");
    dungeon.mutable_enemy()->set_name(enemy1.name());
    Dungeon dungeon2{};
    Enemy enemy2{};
    enemy2.set_name("Steve");
    dungeon2.set_name("Dungeon 2");
    dungeon2.mutable_enemy()->set_name(enemy2.name());
    Dungeon dungeon3{};
    Enemy enemy3{};
    enemy3.set_name("Guy");
    dungeon3.set_name("Dungeon 3");
    dungeon3.mutable_enemy()->set_name(enemy3.name());
    list.components.push_back(dungeon);
    list.components.push_back(dungeon2);
    list.components.push_back(dungeon3);
    list.selectedIndex = 1;

    this->setPlayer(&p);

    auto& pHealth = p.addComponent<Health>(100.0f, 15.0f);

    auto& player = p.addComponent<Player>(10.0f);
    auto& sword = p.addComponent<Sword>(5.0f);

    auto& pTag = p.addComponent<Tag>("player1", false);
    pTag.rendered = false;


    std::cout << "Added module to Room Engine" << std::endl;

    std::cout << "Creating input action" << std::endl;
    //on/off
    //Select
    // moduleManager.addInput(module.deviceId, 18, 1);
    // //Bottom
    // // moduleManager.addInput(module.deviceId, 4, 2);
    //
    // //movement (Diamond)
    // //up
    // moduleManager.addInput(module.deviceId, 26, 3);
    // //Down
    // moduleManager.addInput(module.deviceId, 12, 4);
    // //Left
    // moduleManager.addInput(module.deviceId, 27, 5);
    // //Right
    // moduleManager.addInput(module.deviceId, 14, 6);
    //
    moduleManager.addOutput(module.deviceId, 21, 1);
    moduleManager.addOutput(module.deviceId, 22, 2);

    // actionManager.addAction(InputMessage_button_pressed_tag, module.deviceId, 3, "Move.Up.Start");
    // actionManager.addAction(InputMessage_button_released_tag, module.deviceId, 3, "Move.Up.Stop");
    // actionManager.addAction(InputMessage_button_pressed_tag, module.deviceId, 4, "Move.Down.Start");
    // actionManager.addAction(InputMessage_button_released_tag, module.deviceId, 4, "Move.Down.Stop");
    // actionManager.addAction(InputMessage_button_pressed_tag, module.deviceId, 5, "Move.Left.Start");
    // actionManager.addAction(InputMessage_button_released_tag, module.deviceId, 5, "Move.Left.Stop");
    // actionManager.addAction(InputMessage_button_pressed_tag, module.deviceId, 6, "Move.Right.Start");
    // actionManager.addAction(InputMessage_button_released_tag, module.deviceId, 6, "Move.Right.Stop");

    // actionManager.addAction(InputMessage_button_pressed_tag, module.deviceId, 3, "Switch.Attack");
    // actionManager.addAction(InputMessage_button_pressed_tag, module.deviceId, 4, "Switch.Heal");
    // actionManager.addAction(InputMessage_button_pressed_tag, module.deviceId, 5, "Block");
    // actionManager.addAction(InputMessage_button_pressed_tag, module.deviceId, 2, HEAL);

    // actionManager.switchCurrentContext("base");


    //Context Switching
    // roomEventManager.addRoomEvent("Base Context", {"Return.Base"}, {
    //     "context.switch"
    // }, {}, 0.0f, {
    //     {"context", "base"}
    // });
    //
    // roomEventManager.addRoomEvent("Combat Context", {"Switch.Attack"}, {
    //     "context.switch"
    // }, {}, 0.0f, {
    //     {"context", "combat"}
    // });
    //
    // roomEventManager.addRoomEvent("Heal Context", {"Switch.Heal"}, {
    //     "context.switch"
    // }, {}, 20.0f, {
    //     {"context", "heal"}
    // });

    //Base Room Events
    // roomEventManager.addRoomEvent("Block", {"Block"}, {
    //    //     "block"
    //    // }, {}, 0.0f);

    //Combat Room Events
    setupBattleAttackInputs(module);

    //Heal Room Events
    setupBattleHealInputs(module);

    //Menu Room Events
    setupMenuInputs(module);
    // actionManager.switchCurrentContext("menu");

    //Entity Spawning Room Events
    // roomEventManager.addRoomEvent("Spawn Enemy", {"Spawn.Enemy"}, {
    //     "spawn.entity"
    // }, {}, 0.0f, {
    //         {"entity.tag", eTag.tag}
    // });
    //
    // roomEventManager.addRoomEvent("Spawn Player", {"Spawn.Player"}, {
    //     "spawn.entity"
    // }, {}, 0.0f, {
    //         {"entity.tag", pTag.tag}
    // });
    //
    // roomEventManager.addRoomEvent("Spawn Win", {"NOTHING"}, {
    //     "spawn.entity"
    // }, {}, 0.0f, {
    //         {"entity.tag", "Win"}
    // });

    //Enemy Room Events
    // roomEventManager.addRoomEvent("Enemy Attack", {}, {
    //     "enemy.ai.attack",
    //     "health.update"
    // }, {}, 10.0f, {
    //     {"player.tag",pTag.tag}
    // });

    //Scene Switch Room Events



    /* roomEventManager.addRoomEvent(
        "General",
        std::vector<std::string>{"General"},
        std::vector<std::string>{},
        std::vector<OutputAction>{{ModuleMessage_set_led_tag, module.deviceId, 2}}); */

    // roomEventManager.addRoomEvent(
    //     "Heal",
    //     std::vector<ActionType>{HEAL},
    //     std::vector<std::string>{"damage.calculate"},
    //     std::vector<OutputAction>{{ModuleMessage_set_led_tag, module.deviceId, 2}});

    // // Movement
    // roomEventManager.addRoomEvent("Move Up Start", {"Move.Up.Start"}, {"movement.up.start"}, {});
    // roomEventManager.addRoomEvent("Move Down Start", {"Move.Down.Start"}, {"movement.down.start"}, {});
    // roomEventManager.addRoomEvent("Move Left Start", {"Move.Left.Start"}, {"movement.left.start"}, {});
    // roomEventManager.addRoomEvent("Move Right Start", {"Move.Right.Start"}, {"movement.right.start"}, {});
    //
    // roomEventManager.addRoomEvent("Move Up Stop", {"Move.Up.Stop"}, {"movement.up.stop"}, {});
    // roomEventManager.addRoomEvent("Move Down Stop", {"Move.Down.Stop"}, {"movement.down.stop"}, {});
    // roomEventManager.addRoomEvent("Move Left Stop", {"Move.Left.Stop"}, {"movement.left.stop"}, {});
    // roomEventManager.addRoomEvent("Move Right Stop", {"Move.Right.Stop"}, {"movement.right.stop"}, {});

    // roomEventManager.addRoomEvent("Random Color", {"Color"}, {"color.random", "render.color"}, {});
    // roomEventManager.addRoomEvent("Heal", {"Heal"}, {"health.heal", "color.green", "render.color"}, {});





    // roomEventManager.addRoomEvent("Test Large Attack", {"Combat.Attack"}, {
    //     "combat.attack.large"
    // }, {"Combat.Return"});

    /* roomEventManager.addRoomEvent("Test Scene Switch", {"Test"}, {
        "scene.switch",
        "spawn.puzzle.piece",
        "spawn.puzzle.piece",
        "spawn.puzzle.piece",
        "spawn.puzzle.piece"
    }, {}, 0.0f,{
        {"sceneName", "Puzzle"},
        {"spawn", "cube"}
    }); */

    // roomEventManager.addRoomEvent("Attack", {"Attack"}, {
    //     "combat.attack.calculate",
    //     "combat.attack.apply",
    //     "color.red",
    //     "render.color"
    // }, {}, 60.0f);
}

void World::removeModule(TcpConnection &connection, std::string deviceId) {
    for (auto& e : entities) {
        if (e->hasComponent<ModuleComponent>()) {
            auto& module = e->getComponent<ModuleComponent>();
            if (module.deviceId == deviceId) {
                e->destroy();
            }
        }
    }
}

void World::setupMenuInputs(ModuleComponent &module) {

    // actionManager.addActionContext({"menu", {
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 3, "Menu.Attack"},
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 4, "Menu.Heal"},
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 5, "Menu.Block"},
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 6, "Menu.Blank"},
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 1, "Menu.Return"}
    // }});
    //
    // actionManager.addActionContext({"menu-start", {
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 3, "Menu.Attack"},
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 4, "Menu.Heal"},
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 5, "Menu.Block"},
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 6, "Menu.Blank"},
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 1, "Scene.Battle"}
    // }});

    // roomEventManager.addRoomEvent("Render Input Actions", {"NOTHING"}, {
    // "render.actions"
    // }, {}, 0.0f);
    //
    // roomEventManager.triggerRoomEvent("Render Input Actions");
    //
    // roomEventManager.addRoomEvent("Switch to Battle Scene", {"Scene.Battle"}, {
    //     "scene.switch"
    // }, {"Spawn.Enemy", "Spawn.Player", "Return.Base"}, 0.0f, {
    //         {"sceneName", "Main"}
    // });
    //
    // roomEventManager.addRoomEvent("Menu Attack", {"Menu.Attack"}, {
    //     "render.text"
    // }, {}, 0.0f, {
    //         {"text", "This lets you select the attack you wish to perform. Either the top button for a light attack or the bottom button for a heavy attack."}
    // });
    //
    // roomEventManager.addRoomEvent("Menu Heal", {"Menu.Heal"}, {
    //     "render.text"
    // }, {}, 0.0f, {
    //         {"text", "This lets you select the player you which to heal using the 4 buttons in the diamond pattern."}
    // });
    //
    // roomEventManager.addRoomEvent("Menu Block", {"Menu.Block"}, {
    //     "render.text"
    // }, {}, 0.0f, {
    //         {"text", "This lets you block the next attack within 2 seconds (NOT IMPLEMENTED)"}
    // });
    //
    // roomEventManager.addRoomEvent("Menu Blank", {"Menu.Blank"}, {
    //     "render.text"
    // }, {}, 0.0f, {
    //         {"text", "This button does not do anything in the current context. but action selections may use this button. (Healing, Attacking)"}
    // });
    //
    // roomEventManager.addRoomEvent("Menu Return", {"Menu.Return"}, {
    //     "render.text",
    //     "context.switch",
    //     "render.actions"
    // }, {}, 0.0f, {
    //         {"text", "This lets you return to the main button layout from any action selection you might be doing. (Healing, Attacking) \n "
    //                  "THE NEXT TIME THIS BUTTON IS PRESSED THE GAME WILL START"},
    //     {"context", "menu-start"}
    // });

}

void World::setupBattleAttackInputs(ModuleComponent& module) {
    // actionManager.addActionContext({"combat", {
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 3, "Combat.Attack.Normal"},
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 4, "Combat.Attack.Large"},
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 1, "Return.Base"}
    // }});

    // roomEventManager.addRoomEvent("Attack Normal", {"Combat.Attack.Normal"}, {
    //     "combat.attack.calculate",
    //     "combat.attack.apply",
    //     "health.update"
    // }, {"Return.Base"}, 5.0f, {
    //     {"player.tag", "skeleton_minion"}
    // });
    //
    // roomEventManager.addRoomEvent("Attack Large", {"Combat.Attack.Large"}, {
    //     "combat.attack.calculate",
    //     "combat.attack.large",
    //     "health.update"
    // }, {"Return.Base"}, 20.0f, {
    //     {"player.tag", "skeleton_minion"}
    // });
}

void World::setupBattleHealInputs(ModuleComponent &module) {
    // InputActionContext inputActionContext;
    // inputActionContext.set_name("heal");
    // auto healp1 = inputActionContext.add_actions();
    // auto input = healp1->message().input_message();
    // input.set_inputid(3);
    // healp1->action().
    // actionManager.addActionContext({"heal", {
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 3, "Heal.Player1"},
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 4, "Heal.Player2"},
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 5, "Heal.Player3"},
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 6, "Heal.Player4"},
    //     {weckest_hardware_InputMessage_button_pressed_tag, module.deviceId, 1, "Return.Base"}
    // }});

    // roomEventManager.addRoomEvent("Heal Player 1", {"Heal.Player1"}, {
    //     "health.heal",
    //     "health.update"
    // }, {"Return.Base"}, 0.0f, {
    //     {"player.tag", "player1"}
    // });
    //
    // roomEventManager.addRoomEvent("Heal Player 2", {"Heal.Player2"}, {
    //     "health.heal",
    //     "health.update"
    // }, {"Return.Base"}, 0.0f, {
    //     {"player.tag", "player1"}
    // });
    //
    // roomEventManager.addRoomEvent("Heal Player 3", {"Heal.Player3"}, {
    //     "health.heal",
    //     "health.update"
    // }, {"Return.Base"}, 0.0f, {
    //     {"player.tag", "player1"}
    // });
    //
    // roomEventManager.addRoomEvent("Heal Player 4", {"Heal.Player4"}, {
    //     "health.heal",
    //     "health.update"
    // }, {"Return.Base"}, 0.0f, {
    //     {"player.tag", "player1"}
    // });
}
