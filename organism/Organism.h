//
// Created by fen on 25/03/25.
//

#ifndef FENWORLD_CPP_ORGANISM_H
#define FENWORLD_CPP_ORGANISM_H

#include <string>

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
    public:
        const XYCoords &getPosition() const;

    protected:
        int age;
        ::fen::fenworld::World &world;
    public:
        Organism(int initiative, int strength, XYCoords position, int age, World &world);

        virtual const std::string name() = 0;

        // todo: redo the parameter list once the world renderer situation is clear
        virtual void draw() = 0;

        void tickAge();

        virtual void action() = 0;

        virtual void onCollide(World &world, Organism &organism) = 0;

        virtual int getAge() const;

        virtual int getInitiative() const;

        virtual int getStrength() const;

        virtual int getX() const;

        virtual int getY() const;
    };

}

#endif //FENWORLD_CPP_ORGANISM_H
