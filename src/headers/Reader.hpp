#pragma once
#include "Board.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cctype>

class Reader {
    private:
        std::string filePath_;
        Board loadedBoard_;
    public:
        Reader(std::string filePath);
        ~Reader() = default;

        Board& loadBoard();
        Board loadGUIBoard();
        static Board loadBoardFromText(const std::string& text);
};
