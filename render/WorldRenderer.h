//
// Created by fen on 22/04/25.
//

#ifndef WORLDRENDERER_H
#define WORLDRENDERER_H
#include <memory>
#include "../World.h"
#include <ncurses.h>

namespace fen::fenworld::render {
    class WorldRenderer {
        enum class RendererMode {NORMAL, INSPECT, EXIT};

        const static inline int STATUS_HEIGHT = 3;

        std::shared_ptr<World> world;

        WINDOW* playfieldWindow;
        WINDOW* logWindow;
        WINDOW* statusWindow;

        int numericArgument;
        int scrollAmount;
        bool roundLogsOnly;
        WorldAction currentAction;
        std::string statusMessage;
        bool alive;

        RendererMode mode;

        void increaseNumericArgument(int input);

        void processInput(int input);

        void drawPlayfield();

        void drawLogs();

        void drawHumanInfo();

        void drawStatus();

        void draw();
    public:

        explicit WorldRenderer(std::shared_ptr<World> world);

        ~WorldRenderer();

        void setup();

        bool act();
    };
}

#endif //WORLDRENDERER_H
