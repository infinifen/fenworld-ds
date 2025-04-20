//
// Created by fen on 21/04/25.
//

#ifndef WORLDACTION_H
#define WORLDACTION_H

namespace fen::fenworld {
    enum class WorldAction {
        NONE = 0,
        GO_UP = 1 << 0,
        GO_DOWN = 1 << 1,
        GO_LEFT = 1 << 2,
        GO_RIGHT = 1 << 3,
        ABILITY = 1 << 4,
    };
}

#endif //WORLDACTION_H
