#include "headers/Reader.hpp"
#include "headers/GUI.hpp"
#include <iostream>

int main() {
    try {
        std::string testFile = "test/map1.txt"; 
        Reader reader(testFile);
        
       Board board = reader.loadGUIBoard();
        board.printInfo(); 

        int ukuranKotak = 64; 
        GUI gui(ukuranKotak);
        
        gui.init(board.rows, board.cols);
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