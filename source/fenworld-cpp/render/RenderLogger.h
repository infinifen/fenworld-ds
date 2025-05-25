//
// Created by fen on 22/04/25.
//

#ifndef RENDERLOGGER_H
#define RENDERLOGGER_H
#include <vector>

#include "../AbstractLogger.h"

namespace fen::fenworld::render {

    class RenderLogger : public AbstractLogger {
        std::vector<std::string> logs;
        std::vector<std::string> roundLogs;

    public:
        const std::vector<std::string> & getLogs() const;
        const std::vector<std::string> & getRoundLogs() const;

        ~RenderLogger() override = default;

        void roundStart() override;

        void worldLog(LogLevel level, const std::string &message) override;

        void organismLog(LogLevel level, organism::Organism *organism, const std::string &message) override;
    };

}

#endif //RENDERLOGGER_H
