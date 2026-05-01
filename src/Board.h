#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <string>

struct Board {
    int rows;
    int cols;
    
    std::vector<std::string> grid;
    std::vector<std::vector<int>> costs;

    int start_x, start_y;
    int goal_x, goal_y;
    
    int max_target_number;
};

#endif