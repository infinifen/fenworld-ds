//
// Created by fen on 28/03/25.
//

#ifndef FENWORLD_CPP_XYCOORDS_H
#define FENWORLD_CPP_XYCOORDS_H

#include <utility>
#include <ostream>

namespace fen::fenworld {

    struct XYCoords {
    private:
        int _x;
        int _y;

    public:
        int x() const;

        void setX(int x);

        int y() const;

        void setY(int y);

        bool operator==(const XYCoords & xy) const = default;
        bool operator<(const XYCoords & xy) const;

        XYCoords(std::pair<int, int> pair1);
        XYCoords(std::pair<int, int> &&xy);

        XYCoords(int x, int y);

        operator std::pair<int, int>();

        XYCoords operator+(XYCoords other) const;

        XYCoords operator-(XYCoords other) const;

        void operator+=(XYCoords other);
        void operator-=(XYCoords other);

    };

    std::ostream& operator<<(std::ostream& os, const XYCoords& xy);
}

#endif //FENWORLD_CPP_XYCOORDS_H
