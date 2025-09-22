#include "Game.h"
#include <iostream>

int main() {
    try {
        TreeAdventureGame game;
        game.startGame();
    } catch (const std::exception& e) {
        std::cerr << "An error occurred: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}