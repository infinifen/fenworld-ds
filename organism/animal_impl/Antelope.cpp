//
// Created by fen on 19/04/25.
//

#include "Antelope.h"

#include "../../rngutil.h"

namespace fen::fenworld::organism {
    std::optional<XYCoords> Antelope::getPossibleRunawaySpace() {
        return getPossibleChildSpace();
    }

    std::vector<XYCoords> Antelope::getPotentialMoves() {
        std::vector<XYCoords> moves;
        for (int i = -2; i <= 2; i++) {
            for (int j = -2; j <= 2; j++) {
                if (i * j != 0) {
                    auto xy = XYCoords(i, j) + position;
                    if (world.isSquareValid(xy)) {
                        moves.push_back(xy);
                    }
                }
            }
        }
        return moves;
    }

    Antelope::Antelope(const XYCoords &position, int age, World &world): Animal(4, 4, position, age, world) {
    }

    Antelope::Antelope(World &world): Animal(world) {
    }

    std::string Antelope::name() {
        return "Antelope";
    }

    std::string Antelope::getSpecies() const {
        return "animal.antelope";
    }

    char Antelope::drawCharacter() {
        return 'A';
    }

    Organism *Antelope::makeChild(XYCoords pos) {
        return new Antelope(pos, 0, world);
    }

    void Antelope::onCollide(Organism &attacker) {
        if (world.getRng().roll(RUNAWAY_CHANCE)) {
            auto pos = getPossibleRunawaySpace();
            if (pos) {
                world.organismLog(LogLevel::INFO, this, "Antelope evades the attack.");
                moveTo(*pos);
                return;
            }
            world.organismLog(LogLevel::WARNING, this, "Antelope has no suitable runaway space.");
        }
        Animal::onCollide(attacker);
    }
}
