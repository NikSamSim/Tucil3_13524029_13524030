#pragma once
#include <vector>
#include <string>
#include <utility>

struct Board {
    int rows;
    int cols;
    
    std::vector<std::string> grid;
    std::vector<std::vector<int>> costs;

    int start_x, start_y;
    int goal_x, goal_y;
    
    int max_target_number;

    // Simpan koordinat angka 0-9 untuk perhitungan heuristik
    std::vector<std::pair<int, int>> number_coords;
};
