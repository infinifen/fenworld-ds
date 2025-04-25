#include <iostream>
#include <sstream>
#include "World.h"
#include "organism/OrganismFactory.h"
#include "organism/animal_impl/Antelope.h"
#include "organism/animal_impl/Fox.h"
#include "organism/animal_impl/Human.h"
#include "organism/animal_impl/Sheep.h"
#include "organism/animal_impl/Turtle.h"
#include "organism/animal_impl/Wolf.h"
#include "organism/plant_impl/Hogweed.h"
#include "organism/plant_impl/Nightshade.h"
#include "organism/plant_impl/Dandelion.h"
#include "organism/plant_impl/Grass.h"
#include "organism/plant_impl/Guarana.h"
#include "render/RenderLogger.h"
#include "render/WorldRenderer.h"

using namespace fen::fenworld;

#define REG_SPECIES(ID, CLASS) fact.registerSpecies(ID, [](auto& world) { return new organism::CLASS(world); }, \
                                                        [](auto xy, auto age, auto& world) { return new organism::CLASS(xy, age, world); });

int main() {
    std::cout << "Hello, World!" << std::endl;
    std::shared_ptr<AbstractLogger> logger = std::make_shared<render::RenderLogger>();
    auto fact = organism::OrganismFactory();
    REG_SPECIES("animal.antelope", Antelope);
    REG_SPECIES("animal.sheep", Sheep);
    REG_SPECIES("animal.fox", Fox);
    REG_SPECIES("animal.human", Human);
    REG_SPECIES("animal.turtle", Turtle);
    REG_SPECIES("animal.wolf", Wolf);
    REG_SPECIES("plant.dandelion", Dandelion);
    REG_SPECIES("plant.grass", Grass);
    REG_SPECIES("plant.guarana", Guarana);
    REG_SPECIES("plant.hogweed", Hogweed);
    REG_SPECIES("plant.nightshade", Nightshade);
    auto fact2 = organism::OrganismFactory(fact);
    auto world = std::make_shared<World>(24, 24, std::mt19937(12622312984239), logger, std::move(fact)); // NOLINT(*-msc51-cpp)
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
    // new organism::Nightshade({5, 6}, 0, *world);
    new organism::Hogweed({6, 6}, 0, *world);
    new organism::Nightshade({7, 6}, 0, *world);
    new organism::Hogweed({6, 5}, 0, *world);
    new organism::Human({8, 8}, 0, *world);
    std::stringstream ss;
    world->serialize(std::cout);
    world->serialize(ss);
    auto logger2 = std::make_shared<render::RenderLogger>();
    auto world2 = World::deserialize(ss, logger2, std::move(fact2));
    auto world2ptr = std::make_shared<World>(world2);
    auto renderer = std::make_unique<render::WorldRenderer>(world2ptr);
    renderer->setup();
    for (;;) {
        if (!renderer->act()) break;
    }

    return 0;
}
