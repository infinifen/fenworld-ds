//
// Created by fen on 27/05/25.
//

#include "WorldViewScreen.h"
#include "WorldViewScreen.h"
#include <nds.h>

#include "NdsLogger.h"
#include "organismtiles.h"

namespace fen::fenworldds {

    void WorldViewScreen::clearMap() {
        dmaFillHalfWords(0, bgGetMapPtr(bgId), bgWidthTiles * bgWidthTiles);
    }

    void WorldViewScreen::drawOrganisms() {
        for (auto org : world->getOrganisms()) {
            XYCoords pos = org->getPosition();
            // check if organism is in bounds; the screen can display a 16x12 area at once
            if (
                pos.x() - xViewOffset < 0 || pos.x() - xViewOffset >= 16
                || pos.y() - yViewOffset < 0 || pos.y() - yViewOffset >= 12) {
                continue;
            }
            if (!speciesToTileIndex.contains(org->getSpecies())) {
                continue;
            }
            u8 tileOffset = (u8) speciesToTileIndex.at(org->getSpecies());
            u16 mapOffset = bgWidthTiles * 2 * (pos.y() - yViewOffset) + 2 * (pos.x() - xViewOffset);
            u16* mapPtr = bgGetMapPtr(bgId);
            mapPtr[mapOffset] = tileOffset;
            mapPtr[mapOffset + 1] = tileOffset + 1;
            mapPtr[mapOffset + bgWidthTiles] = tileOffset + 2;
            mapPtr[mapOffset + bgWidthTiles + 1] = tileOffset + 3;
        }
    }

    WorldViewScreen::WorldViewScreen(std::shared_ptr<World> world, std::shared_ptr<AbstractLogger> logger)
        : world(world), logger(logger), bgId(0), xViewOffset(0), yViewOffset(0), currentAction(WorldAction::NONE), logOffset(0) {
        if (speciesToTileIndex.empty()) {
            speciesToTileIndex.insert({
                {"animal.human", OrganismTiles::HUMAN},
                {"animal.wolf", OrganismTiles::WOLF},
                {"animal.fox", OrganismTiles::FOX},
                {"animal.antelope", OrganismTiles::ANTELOPE},
                {"animal.turtle", OrganismTiles::TURTLE},
                {"animal.sheep", OrganismTiles::SHEEP},
                {"plant.grass", OrganismTiles::GRASS},
                {"plant.dandelion", OrganismTiles::DANDELION},
                {"plant.guarana", OrganismTiles::GUARANA},
                {"plant.nightshade", OrganismTiles::NIGHTSHADE},
                {"plant.hogweed", OrganismTiles::HOGWEED},
            });
        }
    }

    void WorldViewScreen::setup() {
        vramSetBankA(VRAM_A_MAIN_BG_0x06000000);
        bgId = bgInit(3, BgType_Rotation, BgSize_ER_512x512, 0, 4);
        dmaCopy(organismtilesTiles, bgGetGfxPtr(bgId), organismtilesTilesLen);
        dmaCopy(organismtilesPal, BG_PALETTE, organismtilesPalLen);
        BG_PALETTE[1] = 0xFFFF; // "fix" for black background for now; replace black with white
        clearMap();
        drawOrganisms();
    }

    void WorldViewScreen::updateViewOffset(bool &needsRedraw, u16 down) {
        if (down & KEY_LEFT && xViewOffset > 0) {
            xViewOffset--;
            needsRedraw = true;
        }

        if (down & KEY_RIGHT) {
            xViewOffset++;
            needsRedraw = true;
        }

        if (down & KEY_UP && yViewOffset > 0) {
            yViewOffset--;
            needsRedraw = true;
        }

        if (down & KEY_DOWN) {
            yViewOffset++;
            needsRedraw = true;
        }
    }

    void WorldViewScreen::updateWorldAction(u16 down) {
        if (down & KEY_LEFT) {
            if (currentAction & WorldAction::GO_RIGHT) {
                currentAction ^= WorldAction::GO_RIGHT;
            }
            currentAction ^= WorldAction::GO_LEFT;
        }

        if (down & KEY_RIGHT) {
            if (currentAction & WorldAction::GO_LEFT) {
                currentAction ^= WorldAction::GO_LEFT;
            }
            currentAction ^= WorldAction::GO_RIGHT;
        }

        if (down & KEY_UP) {
            if (currentAction & WorldAction::GO_DOWN) {
                currentAction ^= WorldAction::GO_DOWN;
            }
            currentAction ^= WorldAction::GO_UP;
        }

        if (down & KEY_DOWN) {
            if (currentAction & WorldAction::GO_UP) {
                currentAction ^= WorldAction::GO_UP;
            }
            currentAction ^= WorldAction::GO_DOWN;
        }

        if (down & KEY_X) {
            currentAction ^= WorldAction::ABILITY;
        }

        if (down & KEY_B) {
            currentAction = WorldAction::NONE;
        }

    }

    void WorldViewScreen::updateLogOffset(bool& needsRedraw, u16 down) {
        if (down & KEY_UP) {
            if (logOffset > 0) {
                needsRedraw = true;
                logOffset--;
            }
        }

        if (down & KEY_DOWN) {
            needsRedraw = true;
            logOffset++;
        }
    }

    void WorldViewScreen::act() {
        bool needsRedraw = false;
        bool logNeedsRedraw = false;
        swiWaitForVBlank();

        scanKeys();
        u16 held = keysHeld();
        u16 down = keysDown();


        if (held & KEY_Y) {
            updateViewOffset(needsRedraw, down);
        } else if (held & KEY_L) {
            updateLogOffset(logNeedsRedraw, down);
        } else {
            updateWorldAction(down);
        }

        if (down & KEY_R) {
            world->randomize(0.1);
            needsRedraw = true;
        }

        if (down & KEY_A) {
            world->doRound(currentAction);
            needsRedraw = true;
        }

        if (needsRedraw) {
            clearMap();
            drawOrganisms();
        }

        if (needsRedraw || logNeedsRedraw) {
            NdsLogger* logger = (NdsLogger*) world->getLogger().get();
            printf("\x1b[c");
            auto iter = logger->getLogs().rbegin() + logOffset;

            for (int i = 0; i < 24; i++) {
                if (iter >= logger->getLogs().rend()) {
                    return;
                }
                auto& message = *iter;
                printf("%s\n", message.c_str());
                ++iter;
            }
        }


    }
}
