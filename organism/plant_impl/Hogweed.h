//
// Created by fen on 20/04/25.
//

#ifndef HOGWEED_H
#define HOGWEED_H
#include "Nightshade.h"

namespace fen::fenworld::organism {

    class Hogweed final : public Nightshade {
    public:
        inline std::string name() override;

        inline std::string getSpecies() const override;

        Hogweed(const XYCoords &position, int age, World &world)
            : Nightshade(position, age, world) {
            seedProbability = 0.04;
            strength = 99;
        }

        explicit Hogweed(World& world): Nightshade(world) {
            seedProbability = 0.04;
            strength = 99;
        }

        inline Organism * makeChild(XYCoords pos) override;

        void action(WorldAction action) override;

        char drawCharacter() override;
    };

    inline std::string Hogweed::name() {
        return "Hogweed";
    }

    inline std::string Hogweed::getSpecies() const {
        return "plant.hogweed";
    }

    inline Organism * Hogweed::makeChild(XYCoords pos) {
        return new Hogweed(pos, 0, world);
    }

    inline void Hogweed::action(WorldAction action) {
        for (auto xy: world.adjacentSquares(getPosition())) {
            auto organism = world.findAt(xy, [&](auto org) {
                return org->getSpecies().starts_with("animal");
            });
            if (organism) {
                world.kill(**organism);
            }
        }
        Nightshade::action(action);
    }

    inline char Hogweed::drawCharacter() {
        return '!';
    }

}

#endif //HOGWEED_H
