//
// Created by fen on 28/03/25.
//

#include "XYCoords.h"

namespace fen::fenworld {
    XYCoords::operator std::pair<int, int>()  {
        return {_x, _y};
    }

    XYCoords XYCoords::operator+(XYCoords other) const {
        return {this->_x + other._x, this->_y + other._y};
    }
    XYCoords XYCoords::operator-(XYCoords other) const {
        return {this->_x - other._x, this->_y - other._y};
    }

    int XYCoords::x() const {
        return _x;
    }

    void XYCoords::setX(int x) {
        this->_x = x;
    }

    int XYCoords::y() const {
        return _y;
    }

    void XYCoords::setY(int y) {
        this->_y = y;
    }

    bool XYCoords::operator<(const XYCoords &xy) const {
        return _x < xy._x || _x == xy._x && _y < xy._y;
    }

    XYCoords::XYCoords(std::pair<int, int> xy) : _x(xy.first), _y(xy.second) {}
    XYCoords::XYCoords(std::pair<int, int>&& xy) : _x(xy.first), _y(xy.second) {}
    XYCoords::XYCoords(int x, int y) : _x(x), _y(y) {}

    void XYCoords::operator-=(XYCoords other) {
        this->_x -= other._x;
        this->_y -= other._y;
    }

    void XYCoords::operator+=(XYCoords other) {
        this->_x += other._x;
        this->_y += other._y;
    }

    std::ostream &operator<<(std::ostream &os, const XYCoords &xy) {
        os << "(" << xy.x() << ", " << xy.y() << ")";
        return os;
    }

}