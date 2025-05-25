#include <iostream>
#include <sstream>
#define ARM9
#include <nds.h>
#undef ARM9

#include "fenworld-cpp/organism/OrganismFactory.h"
#include "fenworld-cpp/World.h"
#include "fenworld-cpp/organism/animal_impl/Antelope.h"
#include "fenworld-cpp/organism/animal_impl/Fox.h"
#include "fenworld-cpp/organism/animal_impl/Human.h"
#include "fenworld-cpp/organism/animal_impl/Sheep.h"
#include "fenworld-cpp/organism/animal_impl/Turtle.h"
#include "fenworld-cpp/organism/animal_impl/Wolf.h"
#include "fenworld-cpp/organism/plant_impl/Hogweed.h"
#include "fenworld-cpp/organism/plant_impl/Nightshade.h"
#include "fenworld-cpp/organism/plant_impl/Dandelion.h"
#include "fenworld-cpp/organism/plant_impl/Grass.h"
#include "fenworld-cpp/organism/plant_impl/Guarana.h"
#include "fenworld-cpp/render/RenderLogger.h"

using namespace fen::fenworld;

#define REG_SPECIES(ID, CLASS) fact.registerSpecies(ID, [](auto& world) { return new organism::CLASS(world); }, \
                                                        [](auto xy, auto age, auto& world) { return new organism::CLASS(xy, age, world); }, true);

[[noreturn]] int main() {
    consoleDemoInit();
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
    auto world = std::make_shared<World>(24, 24, logger, std::move(fact)); // NOLINT(*-msc51-cpp)

    world->randomize(0.1);
    int rounds = 0;
    while (true) {
        do {
            scanKeys();
            swiWaitForVBlank();
        } while (! (keysDown() & KEY_A));
        rounds++;
        world->doRound(WorldAction::NONE);
        printf("\x1b[2J");
        printf("rounds: %d\n", rounds);
        render::RenderLogger* rl = (render::RenderLogger*) logger.get();
        for (auto& msg: rl->getRoundLogs()) {
            printf("%s\n", msg.c_str());
        }
    }
}
