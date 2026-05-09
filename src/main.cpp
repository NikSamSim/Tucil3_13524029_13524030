#include "headers/GUI.hpp"
#include <iostream>

int main() {
    try {
        Board board{};

        int ukuranKotak = 64; 
        GUI gui(ukuranKotak);
        
        gui.init(0, 0);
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
