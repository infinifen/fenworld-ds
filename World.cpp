//
// Created by fen on 25/03/25.
//

#include <algorithm>
#include <optional>
#include <iostream>
#include "World.h"
#include "XYCoords.h"

namespace fen::fenworld {
    std::optional<organism::Organism *> World::findAt(XYCoords xy) {
        int x = xy.x, y = xy.y;
        auto found = std::find_if(this->organisms.begin(), this->organisms.end(), [&](const organism::Organism *o) {
            return o->getX() == x && o->getY() == y;
        });
        return found == this->organisms.end() ? std::nullopt : std::make_optional<organism::Organism *>(*found);
    }

    std::vector<XYCoords> World::adjacentSquares(XYCoords coords) const {
        std::vector<XYCoords> candidates = {
                {-1, -1},
                {0,  -1},
                {1,  -1},
                {-1, 0},
                {1,  0},
                {-1, 1},
                {0,  1},
                {1,  1},
        };
        std::ranges::for_each(candidates, [&](XYCoords& xy) { xy += coords; });
        // return std::ranges::views::filter(candidates, [&](auto a) {return true;});
        std::erase_if(candidates, [&](auto a) {
            return !this->isSquareValid(a);
        });
        return candidates;
    }

    int World::getHeight() const {
        return height;
    }

    int World::getWidth() const {
        return width;
    }

    const std::vector<organism::Organism *> &World::getOrganisms() const {
        return organisms;
    }

    bool World::isSquareValid(XYCoords xy) const {
        return xy.x >= 0 && xy.y >= 0 && xy.x < this->width && xy.y < this->height;
    }

    World::World(int width, int height) : width(width), height(height) {
        this->organisms = std::vector<organism::Organism *>();
    }

    void World::log(const std::string &msg) {
        std::cout << msg << std::endl;
    }

    void World::registerOrganism(organism::Organism *org) {
        this->organisms.push_back(org);
    }
}