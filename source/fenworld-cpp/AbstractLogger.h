//
// Created by fen on 22/04/25.
//

#ifndef ABSTRACTLOGGER_H
#define ABSTRACTLOGGER_H
#include <string>

#include "LogLevel.h"

namespace fen::fenworld {
    namespace organism {
        class Organism;
    }

    class AbstractLogger {
    public:
        virtual ~AbstractLogger() = default;

        virtual void roundStart() = 0;
        virtual void worldLog(LogLevel level, const std::string& message) = 0;
        virtual void organismLog(LogLevel level, organism::Organism* organism, const std::string& message) = 0;
    };

}

#endif //ABSTRACTLOGGER_H
