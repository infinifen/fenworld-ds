//
// Created by fen on 18/04/25.
//

#include "LogLevel.h"

#include <iostream>


namespace fen::fenworld {
    std::ostream& operator<<(std::ostream& os, const LogLevel& level) {
        switch (level) {
            case LogLevel::DEBUG:
                os << "DEBUG";
                break;
            case LogLevel::INFO:
                os << "INFO";
                break;
            case LogLevel::WARNING:
                os << "WARN";
                break;
            case LogLevel::ERROR:
                os << "ERROR";
                break;
        }
        return os;
    }
}