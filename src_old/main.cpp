#include "game.hpp"

int main() {
    Game game;

    if (!game.initialize()) {
        return 1;
    }

    return 0;
}
