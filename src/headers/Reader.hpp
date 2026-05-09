#pragma once
#include "Board.hpp"
#include <string>

class Reader {
    public:
        static Board loadBoardFromText(const std::string& text);
};
