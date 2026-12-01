//
// Created by Weckest on 2026-11-30.
//

#ifndef ROOMENGINE_LOOTSYSTEM_H
#define ROOMENGINE_LOOTSYSTEM_H
#include <random>


class World;

class LootSystem {
public:
    LootSystem(World& world);

private:
    int generateRandomNumber(std::mt19937 &gen, int min, int max) const;
};


#endif //ROOMENGINE_LOOTSYSTEM_H