//
// Created by fen on 09/06/25.
//

#include "NdsLogger.h"

#include <sstream>

#include "fenworld-cpp/organism/Organism.h"

void fen::fenworldds::NdsLogger::push_with_max_check(std::deque<std::string> &log, const std::string &message) {
    if (log.size() >= MessageLimit) {
        log.pop_front();
    }
    log.push_back(message);
}

fen::fenworldds::NdsLogger::NdsLogger() : logs(), roundLogs() {
}

void fen::fenworldds::NdsLogger::roundStart() {
    roundLogs.clear();
}

void fen::fenworldds::NdsLogger::worldLog(fenworld::LogLevel level, const std::string &message) {
    push_with_max_check(logs, message);
    push_with_max_check(roundLogs, message);
}

void fen::fenworldds::NdsLogger::organismLog(fenworld::LogLevel level, fenworld::organism::Organism *organism,
    const std::string &message) {
    std::stringstream ss;
    ss << "[" << organism->name() << ']' << ' ' << message;
    std::string str = ss.str();
    push_with_max_check(logs, str);
    push_with_max_check(roundLogs, str);
}


