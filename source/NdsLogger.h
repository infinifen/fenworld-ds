//
// Created by fen on 09/06/25.
//

#ifndef NDSLOGGER_H
#define NDSLOGGER_H
#include <deque>

#include "fenworld-cpp/AbstractLogger.h"


namespace fen::fenworldds {
    class NdsLogger : public fenworld::AbstractLogger {
    private:
        std::deque<std::string> logs;
        std::deque<std::string> roundLogs;
        static const int MessageLimit = 500;

        void push_with_max_check(std::deque<std::string>& log, const std::string& message);

    public:
        ~NdsLogger() override = default;

        NdsLogger();

        void roundStart() override;

        void worldLog(fenworld::LogLevel level, const std::string &message) override;

        void organismLog(fenworld::LogLevel level, fenworld::organism::Organism *organism,
            const std::string &message) override;

        const std::deque<std::string> & getLogs() const {
            return logs;
        }

        const std::deque<std::string> & getRoundLogs() const {
            return roundLogs;
        }
    };
}



#endif //NDSLOGGER_H
