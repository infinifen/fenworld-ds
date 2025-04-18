#include <iostream>
#include "World.h"
#include "organism/TestOrganism.h"
#include "organism/animal_impl/Sheep.h"

using namespace fen::fenworld;

int main() {
    std::cout << "Hello, World!" << std::endl;
    auto world = World(10, 10, std::mt19937(123)); // NOLINT(*-msc51-cpp)
    new organism::Sheep({0, 0}, 0, world);
    for (organism::Organism* o : world.getOrganisms()) {
        std::cout << o->name();
    }
    for (XYCoords& xy : world.adjacentSquares({0, 0})) {
        std::cout << xy << std::endl;
    }
    world.doRound();

    return 0;
}