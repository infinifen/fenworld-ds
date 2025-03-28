#include <iostream>
#include "World.h"

using namespace fen::fenworld;

int main() {
    std::cout << "Hello, World!" << std::endl;
    auto world = World(1, 2);
    for (XYCoords& xy : world.adjacentSquares({0, 0})) {
        std::cout << xy << std::endl;
    }

    return 0;
}