#include <iostream>
#include "World.h"
#include "organism/TestOrganism.h"

using namespace fen::fenworld;

int main() {
    std::cout << "Hello, World!" << std::endl;
    auto world = World(1, 2);
    auto org = new organism::TestOrganism(0, 0, {0, 0}, 0, world);
    for (organism::Organism* o : world.getOrganisms()) {
        std::cout << o->name();
    }
    for (XYCoords& xy : world.adjacentSquares({0, 0})) {
        std::cout << xy << std::endl;
    }

    return 0;
}