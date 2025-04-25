#include <iostream>
#include <sstream>
#include "organism/OrganismFactory.h"
#include "World.h"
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
                                                        [](auto xy, auto age, auto& world) { return new organism::CLASS(xy, age, world); }, true);

int main() {
    std::cout << "Hello, World!" << std::endl;

    auto fact = organism::OrganismFactory();
    REG_SPECIES("animal.antelope", Antelope);
    REG_SPECIES("animal.sheep", Sheep);
    REG_SPECIES("animal.fox", Fox);
    REG_SPECIES("animal.turtle", Turtle);
    REG_SPECIES("animal.wolf", Wolf);
    REG_SPECIES("plant.dandelion", Dandelion);
    REG_SPECIES("plant.grass", Grass);
    REG_SPECIES("plant.guarana", Guarana);
    REG_SPECIES("plant.hogweed", Hogweed);
    REG_SPECIES("plant.nightshade", Nightshade);
    fact.registerSpecies("animal.human", [](auto &world) { return new organism::Human(world); },
                         [](auto xy, auto age, auto &world) { return new organism::Human(xy, age, world); }, false);

    std::shared_ptr<AbstractLogger> logger = std::make_shared<render::RenderLogger>();
    auto world = std::make_shared<World>(24, 24, std::mt19937(std::random_device{}()), logger, std::move(fact)); // NOLINT(*-msc51-cpp)
    std::stringstream ss;
    auto renderer = std::make_unique<render::WorldRenderer>(world);
    renderer->setup();
    for (;;) {
        if (!renderer->act()) break;
    }

    return 0;
}
