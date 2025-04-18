//
// Created by fen on 18/04/25.
//

#ifndef LOGLEVEL_H
#define LOGLEVEL_H
#include <iosfwd>


namespace fen::fenworld {
    enum class LogLevel {
        DEBUG = 0,
        INFO = 1,
        WARNING = 2,
        ERROR = 3,
    };
    std::ostream& operator<<(std::ostream& os, const LogLevel& level);
}

#endif //LOGLEVEL_H
