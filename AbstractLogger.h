//
// Created by fen on 22/04/25.
//

#ifndef ABSTRACTLOGGER_H
#define ABSTRACTLOGGER_H
#include <string>

#include "LogLevel.h"
#include "organism/Organism.h"

namespace fen::fenworld {

    class AbstractLogger {
    public:
        virtual ~AbstractLogger() = default;

        virtual void worldLog(LogLevel level, const std::string& message) = 0;
        virtual void organismLog(LogLevel level, organism::Organism* organism, const std::string& message) = 0;
    };

}

#endif //ABSTRACTLOGGER_H
