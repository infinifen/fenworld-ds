//
// Created by fen on 22/04/25.
//

#include "RenderLogger.h"

#include <sstream>
#include "../organism/Organism.h"

namespace fen::fenworld::render {
    const std::vector<std::string> & RenderLogger::getLogs() const {
        return logs;
    }

    const std::vector<std::string> & RenderLogger::getRoundLogs() const {
        return roundLogs;
    }

    void RenderLogger::roundStart() {
        roundLogs.clear();
    }

    void RenderLogger::worldLog(LogLevel level, const std::string &message) {
        // std::stringstream ss;
        // ss << "[" << level << "]  " << message;
        // logs.push_back(std::move(ss.str()));
        // roundLogs.push_back(std::move(ss.str()));
    }

    void RenderLogger::organismLog(LogLevel level, organism::Organism *organism, const std::string &message) {
        // std::stringstream ss;
        // std::string orgName = organism ? organism->name() : "???";
        // ss << "[" << level << "] (" << orgName << ") " << message;
        // logs.push_back(std::move(ss.str()));
        // roundLogs.push_back(std::move(ss.str()));
    }
}
