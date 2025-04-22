#include <iostream>
#include "World.h"
#include "organism/animal_impl/Antelope.h"
#include "organism/animal_impl/Fox.h"
#include "organism/animal_impl/Human.h"
#include "organism/animal_impl/Sheep.h"
#include "organism/animal_impl/Turtle.h"
#include "organism/animal_impl/Wolf.h"
#include "organism/animal_impl/Human.h"
#include "organism/plant_impl/Grass.h"
#include "organism/plant_impl/Hogweed.h"
#include "organism/plant_impl/Nightshade.h"
#include "render/RenderLogger.h"
#include "render/WorldRenderer.h"

using namespace fen::fenworld;

int main() {
    std::cout << "Hello, World!" << std::endl;
    auto logger = std::make_shared<render::RenderLogger>();
    auto world = std::make_shared<World>(10, 10, std::mt19937(126223329842398459233), std::move(logger)); // NOLINT(*-msc51-cpp)
    new organism::Sheep({0, 0}, 0, *world);
    new organism::Sheep({0, 1}, 0, *world);
    new organism::Wolf({0, 2}, 0, *world);
    // new organism::Turtle({3, 3}, 0, *world);
    // new organism::Turtle({3, 4}, 0, *world);
    // new organism::Turtle({3, 5}, 0, *world);
    // new organism::Turtle({4, 3}, 0, *world);
    // new organism::Turtle({4, 5}, 0, *world);
    // new organism::Turtle({5, 3}, 0, *world);
    // new organism::Turtle({5, 4}, 0, *world);
    // new organism::Turtle({5, 5}, 0, *world);
    // new organism::Fox({4, 4}, 0, *world);
    // new organism::Turtle({7, 7}, 0, *world);
    // new organism::Turtle({8, 7}, 0, *world);
    // new organism::Grass({5, 5}, 0, *world);
    // new organism::Antelope({5, 5}, 0, *world);
    // new organism::Nightshade({5, 6}, 0, *world);
    new organism::Hogweed({6, 6}, 0, *world);
    new organism::Nightshade({7, 6}, 0, *world);
    new organism::Hogweed({6, 5}, 0, *world);
    new organism::Human({8, 8}, 0, *world);
    auto renderer = std::make_unique<render::WorldRenderer>(world);
    renderer->setup();
    for (;;) {
        renderer->mainloop();
    }

    return 0;
}