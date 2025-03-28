//
// Created by fen on 25/03/25.
//

#ifndef FENWORLD_CPP_WORLD_H
#define FENWORLD_CPP_WORLD_H

#include <vector>

namespace fen::fenworld {
    class World;
}

#include "organism/Organism.h"
#include "XYCoords.h"
#include <optional>


namespace fen::fenworld {
    class World {
    private:
        std::vector<organism::Organism *> organisms;
        int width;
        int height;
    public:
        World(int width, int height);

        const std::vector<organism::Organism *> &getOrganisms() const;

        int getWidth() const;

        int getHeight() const;

        std::optional<organism::Organism *> findAt(XYCoords xy);

        std::vector<XYCoords> adjacentSquares(XYCoords coords) const;

        bool isSquareValid(XYCoords xy) const;

        void doRound();

        void draw();

        void log(const std::string& msg);

        void registerOrganism(organism::Organism* org);
    };
} // fenworld

#endif //FENWORLD_CPP_WORLD_H
