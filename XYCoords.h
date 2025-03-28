//
// Created by fen on 28/03/25.
//

#ifndef FENWORLD_CPP_XYCOORDS_H
#define FENWORLD_CPP_XYCOORDS_H

#include <utility>
#include <ostream>

namespace fen::fenworld {

    struct XYCoords {
    public:
        XYCoords(std::pair<int, int> pair1);
        XYCoords(std::pair<int, int> &&xy);

        XYCoords(int x, int y);


        int x;
        int y;

        operator std::pair<int, int>();

        XYCoords operator+(XYCoords other) const;

        XYCoords operator-(XYCoords other) const;

        void operator+=(XYCoords other);
        void operator-=(XYCoords other);

        friend std::ostream& operator<<(std::ostream& os, XYCoords& xy);
    };

}

#endif //FENWORLD_CPP_XYCOORDS_H
