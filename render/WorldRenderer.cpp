//
// Created by fen on 22/04/25.
//

#include "WorldRenderer.h"

#include <sstream>
#include <utility>

#include "RenderLogger.h"

namespace fen::fenworld::render {
    WorldRenderer::WorldRenderer(std::shared_ptr<World> world): playfieldWindow(nullptr), logWindow(nullptr),
                                                                statusWindow(nullptr), numericArgument(0),
                                                                scrollAmount(0),
                                                                roundLogsOnly(false),
                                                                currentAction(WorldAction::NONE), mode(RendererMode::NORMAL), world(std::move(world)),
                                                                alive(true) {
    }

    void WorldRenderer::setup() {
        setlocale(LC_ALL, ""); // can't render the polish characters in my name without this
        initscr();
        start_color();
        clear();
        refresh();
        noecho();
        curs_set(0);
        playfieldWindow = newwin(world->getHeight() + 2, world->getWidth() + 2, 0, 0);
        logWindow = newwin(LINES - STATUS_HEIGHT - 1, 0, 0, world->getWidth() + 2);
        statusWindow = newwin(STATUS_HEIGHT, 0, LINES - STATUS_HEIGHT, 0);
        keypad(playfieldWindow, true);
        wbkgd(playfieldWindow, '.');
        draw();
    }

    void WorldRenderer::increaseNumericArgument(int input) {
        numericArgument *= 10;
        numericArgument += input - '0';
        std::stringstream ss;
        ss << numericArgument;
        statusMessage = ss.str();
    }

    void WorldRenderer::processInput(int input) {
        switch (input) {
            case ' ':
                if (alive && currentAction == WorldAction::NONE) {
                    statusMessage = "please specify an action";
                    break;
                }
                for (int i = 0; i < std::max(1, numericArgument); i++)
                    world->doRound(currentAction);
                statusMessage = "executed turn";
                numericArgument = 0;
                break;

            case 'q':
                mode = RendererMode::EXIT;
                break;

            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
                increaseNumericArgument(input);
                break;

            case 'h':
            case KEY_LEFT:
                if (currentAction & WorldAction::GO_RIGHT) {
                    currentAction ^= WorldAction::GO_RIGHT;
                }
                currentAction ^= WorldAction::GO_LEFT;
                break;

            case 'j':
            case KEY_DOWN:
                if (currentAction & WorldAction::GO_UP) {
                    currentAction ^= WorldAction::GO_UP;
                }
                currentAction ^= WorldAction::GO_DOWN;
                break;

            case 'k':
            case KEY_UP:
                if (currentAction & WorldAction::GO_DOWN) {
                    currentAction ^= WorldAction::GO_DOWN;
                }
                currentAction ^= WorldAction::GO_UP;
                break;

            case 'l':
            case KEY_RIGHT:
                if (currentAction & WorldAction::GO_LEFT) {
                    currentAction ^= WorldAction::GO_LEFT;
                }
                currentAction ^= WorldAction::GO_RIGHT;
                break;

            case ';':
                currentAction = WorldAction::NONE;
                break;

            case 'z':
                currentAction ^= WorldAction::ABILITY;
                break;

            case 'R':
                if (numericArgument == 0) numericArgument = 15;
                world->randomize(std::clamp(0.01, numericArgument / 100.0, 0.95));
                statusMessage = "Made a new random world";
                numericArgument = 0;
                break;

            case '\t':
                scrollAmount = 0;
                roundLogsOnly = !roundLogsOnly;
                break;

            case 'J':
                scrollAmount += std::max(1, numericArgument);
                numericArgument = 0;
                statusMessage = "down";
                break;

            case 'K':
                scrollAmount -= std::max(1, numericArgument);
                scrollAmount = std::max(0, scrollAmount);
                numericArgument = 0;
                statusMessage = "up";
                break;

            case 'g':
                scrollAmount = std::max(0, numericArgument);
                numericArgument = 0;
                statusMessage = "scroll set";
                break;

            default:
                statusMessage = "unknown command";
                numericArgument = 0;
        }
    }

    void WorldRenderer::drawPlayfield() {
        werase(playfieldWindow);
        wborder(playfieldWindow, '|', '|', '-', '-', '+', '+', '+', '+');
        for (auto org: world->getOrganisms()) {
            mvwaddch(playfieldWindow, org->getY() + 1, org->getX() + 1, org->drawCharacter());
        }
    }

    void WorldRenderer::drawLogs() {
        werase(logWindow);
        auto cast_pointer = std::dynamic_pointer_cast<RenderLogger>(world->getLogger());
        if (cast_pointer == nullptr) {
            throw std::runtime_error("Logger type not suitable for WorldRenderer");
        }
        auto &logs = roundLogsOnly ? cast_pointer->getRoundLogs() : cast_pointer->getLogs();
        int logsDrawn = std::min((int) logs.size(), LINES - STATUS_HEIGHT - 2);
        for (int i = 0; i < logsDrawn; i++) {
            auto it = logs.rbegin() + i + scrollAmount;
            if (it >= logs.rend()) break;
            auto string = it->c_str();
            mvwaddstr(logWindow, i + 1, 0, string);
        }
    }

    void WorldRenderer::drawHumanInfo() {
        auto human = std::ranges::find_if(world->getOrganisms(), [&](auto org) {
            return org->getSpecies() == "animal.human";
        });

        if (human == world->getOrganisms().end()) {
            alive = false;
            return;
        }

        if (!alive) {
            mvwaddstr(statusWindow, 2, 0, "You are dead.");
            return;
        }

        mvwprintw(statusWindow, 2, 0, "human: str %d, age %d", (*human)->getStrength(), (*human)->getAge());
    }

    void WorldRenderer::drawStatus() {
        werase(statusWindow);
        mvwprintw(statusWindow, 0, 0, "%lu orgs alive", world->getOrganisms().size());
        mvwaddstr(statusWindow, 1, 0, statusMessage.c_str());
        std::stringstream ss;
        if (currentAction & WorldAction::GO_UP) {
            ss << "u";
        }
        if (currentAction & WorldAction::GO_DOWN) {
            ss << "d";
        }
        if (currentAction & WorldAction::GO_LEFT) {
            ss << "l";
        }
        if (currentAction & WorldAction::GO_RIGHT) {
            ss << "r";
        }
        if (currentAction & WorldAction::ABILITY) {
            ss << "Z";
        }
        auto actionText = ss.str();
        mvwaddstr(statusWindow, 0, COLS - actionText.size() - 1, actionText.c_str());
        drawHumanInfo();
    }

    void WorldRenderer::draw() {
        drawPlayfield();
        drawLogs();
        drawStatus();
        wrefresh(playfieldWindow);
        wrefresh(statusWindow);
        wrefresh(logWindow);
    }

    bool WorldRenderer::act() {
        int input = wgetch(playfieldWindow);
        processInput(input);
        draw();
        return mode != RendererMode::EXIT;
    }

    WorldRenderer::~WorldRenderer() {
        delwin(statusWindow);
        delwin(playfieldWindow);
        delwin(logWindow);
        delwin(stdscr);
        endwin();
    }
}
