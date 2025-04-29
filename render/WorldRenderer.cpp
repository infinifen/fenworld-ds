//
// Created by fen on 22/04/25.
//

#include "WorldRenderer.h"

#include <fstream>
#include <sstream>
#include <utility>

#include "author.h"
#include "RenderLogger.h"

namespace fen::fenworld::render {
    WorldRenderer::WorldRenderer(std::shared_ptr<World> world): playfieldWindow(nullptr), logWindow(nullptr),
                                                                statusWindow(nullptr), numericArgument(0),
                                                                scrollAmount(0),
                                                                roundLogsOnly(false),
                                                                currentAction(WorldAction::NONE),
                                                                mode(RendererMode::NORMAL), world(std::move(world)),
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

    void WorldRenderer::loadWorld(std::string filename) {
        std::fstream file(filename.c_str(), std::ios::in);
        if (file.bad() || file.fail()) {
            statusMessage = "load failed";
            return;
        }
        auto newWorld = World::deserialize(file, std::move(*world));
        world = newWorld;
        file.close();
        statusMessage = "loaded";
        alive = true;
    }

    void WorldRenderer::doCommand() {
        auto split = std::views::split(commandBuf, ' ');
        std::vector<std::string> args;
        for (auto arg: split) {
            args.push_back(std::string{arg.begin(), arg.end()});
        }
        if (args.empty()) return;

        if (args[0] == "q") {
            mode = RendererMode::EXIT;
            return;
        }

        if (args[0] == "load" || args[0] == "e") {
            if (args.size() < 2) {
                statusMessage = "No filename provided";
                return;
            }
            auto &filename = args[1];
            loadWorld(filename);
        } else if (args[0] == "save" || args[0] == "w") {
            if (args.size() < 2) {
                statusMessage = "No filename provided";
                return;
            }
            auto &filename = args[1];
            std::fstream file(filename, std::ios::out);
            world->serialize(file);
            if (file.bad() || file.fail()) {
                statusMessage = "save failed";
            } else {
                statusMessage = "saved";
            }
            file.close();
        } else if (args[0] == "resize") {
            if (args.size() < 3) {
                statusMessage = "not enough args (:resize width height)";
                return;
            }

            int width, height;
            try {
                width = std::stoi(args[1]);
                height = std::stoi(args[2]);
            } catch (const std::exception &e) {
                statusMessage = e.what();
                return;
            }
            if (width < 2 || height < 2) {
                statusMessage = "too small";
                return;
            }

            auto rng = world->getRng().getRng();
            auto logger = world->getLogger();
            auto fact = organism::OrganismFactory(world->getFact());
            world = std::make_shared<World>(width, height, std::move(rng), logger, std::move(fact));
            wbkgd(playfieldWindow, ' ');
            wclear(playfieldWindow);
            wclear(logWindow);
            wrefresh(playfieldWindow);
            wrefresh(logWindow);
            int logHeight = getmaxy(logWindow);
            wresize(logWindow, logHeight, COLS - width - 3);
            mvwin(logWindow, 0, width + 3);
            wresize(playfieldWindow, height + 2, width + 2);
            wbkgd(playfieldWindow, '.');
            alive = true;
            statusMessage = "world resized and reset";
        } else {
            statusMessage = "unknown ex command";
        }
    }

    void WorldRenderer::processCommandModeInput(int input) {
        switch (input) {
            case KEY_BACKSPACE:
                if (!commandBuf.empty()) commandBuf.pop_back();
                break;
            case KEY_ENTER:
            case '\n':
                doCommand();
                // ReSharper disable once CppDFAConstantConditions (false positive)
                if (mode == RendererMode::COMMAND)
                    mode = RendererMode::NORMAL;
                break;
            case '\t':
                statusMessage = "escaped from command mode";
                mode = RendererMode::NORMAL;
            default:
                commandBuf.push_back((char) input);
        }
    }

    void WorldRenderer::processInput(int input) {
        if (mode == RendererMode::COMMAND) {
            processCommandModeInput(input);
            return;
        }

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
                scrollAmount = 0;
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
                alive = true;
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

            case ':':
                commandBuf.clear();
                mode = RendererMode::COMMAND;
                statusMessage = ":";

            default:
                if (isascii(input)) break;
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
        }

        if (!alive) {
            mvwaddstr(statusWindow, 2, 0, "You are dead.");
            return;
        }

        mvwprintw(statusWindow, 2, 0, "human: str %d, age %d", (*human)->getStrength(), (*human)->getAge());
    }

    void WorldRenderer::drawStatus() {
        werase(statusWindow);
        mvwprintw(statusWindow, 0, 0, "%lu orgs alive " AUTHOR_TEXT, world->getOrganisms().size());
        if (mode == RendererMode::NORMAL) {
            mvwaddstr(statusWindow, 1, 0, statusMessage.c_str());
        }
        if (mode == RendererMode::COMMAND) {
            mvwaddch(statusWindow, 1, 0, ':');
            waddstr(statusWindow, commandBuf.c_str());
        }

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
        if (mode == RendererMode::COMMAND) {
            curs_set(1);
        } else {
            curs_set(0);
        }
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
