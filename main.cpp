#include <iostream>
#include "World.h"
#include "organism/animal_impl/Sheep.h"
#include "organism/animal_impl/Wolf.h"
#include "organism/plant_impl/Grass.h"

using namespace fen::fenworld;

int main() {
    std::cout << "Hello, World!" << std::endl;
    auto world = World(10, 10, std::mt19937(123)); // NOLINT(*-msc51-cpp)
    new organism::Sheep({0, 0}, 0, world);
    new organism::Sheep({0, 1}, 0, world);
    new organism::Wolf({0, 2}, 0, world);
    new organism::Grass({5, 5}, 0, world);
    for (;;) {
        std::cin.ignore();
        world.doRound();
    }

    return 0;
}