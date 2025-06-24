//
// Created by fen on 27/05/25.
//

#ifndef WORLDVIEWSCREEN_H
#define WORLDVIEWSCREEN_H
#include <memory>
#define ARM9
#include <nds.h>
#undef ARM9

#include <map>

#include "fenworld-cpp/AbstractLogger.h"
#include "fenworld-cpp/World.h"

using namespace fen::fenworld;

namespace fen::fenworldds {

    class WorldViewScreen {
    private:
        enum class OrganismTiles {
            EMPTY = 0,
            HUMAN = 4,
            WOLF = 8,
            FOX = 12,
            ANTELOPE = 16,
            TURTLE = 20,
            SHEEP = 24,
            GRASS = 28,
            DANDELION = 32,
            GUARANA = 36,
            NIGHTSHADE = 40,
            HOGWEED = 44
        };

        std::shared_ptr<World> world;
        std::shared_ptr<AbstractLogger> logger;
        std::map<std::string, OrganismTiles> speciesToTileIndex;
        int bgId;
        int xViewOffset;
        int yViewOffset;
        int logOffset;
        WorldAction currentAction;
        const int bgWidthTiles = 512 / 8;

        void clearMap();

        void drawOrganisms();

        void updateViewOffset(bool &needsRedraw, u16 down);

        void updateWorldAction(u16 down);

        void updateLogOffset(bool &needsRedraw, u16 down);

    public:
        WorldViewScreen(std::shared_ptr<World> world, std::shared_ptr<AbstractLogger> logger);

        void setup();

        void act();
    };

}

#endif //WORLDVIEWSCREEN_H
