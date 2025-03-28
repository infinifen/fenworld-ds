//
// Created by fen on 28/03/25.
//

#include "XYCoords.h"

namespace fen::fenworld {
    XYCoords::operator std::pair<int, int>()  {
        return {x, y};
    }

    XYCoords XYCoords::operator+(XYCoords other) const {
        return {this->x + other.x, this->y + other.y};
    }
    XYCoords XYCoords::operator-(XYCoords other) const {
        return {this->x - other.x, this->y - other.y};
    }

    XYCoords::XYCoords(std::pair<int, int> xy) : x(xy.first), y(xy.second) {}
    XYCoords::XYCoords(std::pair<int, int>&& xy) : x(xy.first), y(xy.second) {}
    XYCoords::XYCoords(int x, int y) : x(x), y(y) {}

    void XYCoords::operator-=(XYCoords other) {
        this->x -= other.x;
        this->y -= other.y;
    }

    void XYCoords::operator+=(XYCoords other) {
        this->x += other.x;
        this->y += other.y;
    }

    std::ostream &operator<<(std::ostream &os, XYCoords &xy) {
        os << "(" << xy.x << ", " << xy.y << ")";
        return os;
    }

}