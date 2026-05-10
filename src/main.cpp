#include "headers/GUI.hpp"
#include <iostream>

int main() {
    try {
        Board board{};

        GUI gui;
        
        gui.init();
        gui.loadAssets();

        while (!gui.windowShouldClose()) {
            gui.beginDrawing();
            gui.drawBoard(board);
            gui.endDrawing();
        }

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
