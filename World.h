//
// Created by fen on 25/03/25.
//

#ifndef FENWORLD_CPP_WORLD_H
#define FENWORLD_CPP_WORLD_H

#include <functional>
#include <vector>

#include "LogLevel.h"

namespace fen::fenworld {
    class World;
}

#include "organism/Organism.h"
#include "XYCoords.h"
#include <optional>
#include <random>


namespace fen::fenworld {
    class World {
        std::vector<organism::Organism *> organisms;
        int width;
        int height;

    public:
        World(int width, int height, std::mt19937 rng);

        std::mt19937 rng;

        const std::vector<organism::Organism *> &getOrganisms() const;

        int getWidth() const;

        int getHeight() const;

        std::optional<organism::Organism *> findAt(XYCoords xy);

        std::optional<organism::Organism *> findAt(XYCoords xy, const std::function<bool(const organism::Organism *)> &pred);

        std::vector<XYCoords> adjacentSquares(XYCoords coords) const;

        bool isSquareValid(XYCoords xy) const;

        void doRound();

        void draw();

        void log(LogLevel lvl, const std::string &msg);

        void registerOrganism(organism::Organism* org);

        void kill(const organism::Organism & organism);

        void findAndResolveCollision(organism::Organism * animal);
    };
} // fenworld

#endif //FENWORLD_CPP_WORLD_H
