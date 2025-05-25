//
// Created by fen on 25/03/25.
//

#ifndef FENWORLD_CPP_ORGANISM_H
#define FENWORLD_CPP_ORGANISM_H

#include <string>
#include <optional>

namespace fen::fenworld::organism {
    class Organism;
}

#include "../World.h"
#include "../XYCoords.h"

namespace fen::fenworld::organism {

    class Organism {
    protected:
        int initiative;
        int strength;
        XYCoords position;
        XYCoords returnPosition;
        int age;
        World &world;
        bool valid;

        virtual std::optional<XYCoords> getPossibleChildSpace();

    public:
        explicit Organism(World& world);

        Organism(int initiative, int strength, XYCoords position, int age, World &world);

        bool isValid() const;

        const XYCoords &getPosition() const;

        virtual ~Organism() = default;

        void revertPosition();

        virtual std::string name() = 0;
        virtual std::string getSpecies() const = 0;

        virtual char drawCharacter() = 0;

        void tickAge();

        virtual void action(WorldAction action);

        virtual void onCollide(Organism &attacker);

        virtual Organism *makeChild(XYCoords pos);

        virtual int getAge() const;

        virtual int getInitiative() const;

        virtual int getStrength() const;

        virtual void increaseStrength(int amount);

        int getX() const;

        int getY() const;

        void moveTo(XYCoords position);

        virtual void serialize(std::ostream& os);

        virtual void deserialize(std::istream& is);

        static int compareByMoveOrder(const Organism* a, const Organism* b);
    };

}

#endif //FENWORLD_CPP_ORGANISM_H
