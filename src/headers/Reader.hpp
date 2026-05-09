#pragma once
#include "Board.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <sstream>
#include <cctype>
class Reader {
    private:
        std::string filePath_;
    public:
        Reader(std::string filePath);
        ~Reader() = default;

        Board& loadBoard();
        Board loadGUIBoard();
};