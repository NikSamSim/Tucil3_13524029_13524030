#pragma once
#include <vector>
#include <string>
#include <iostream>
#include <map>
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

    // cuma buat bantu sementara sajah
    void printInfo() {
        std::cout << "Grid:\n";
        for (size_t i = 0; i < grid.size(); i++) {
            std::cout << grid[i] << "\n";
        }

        std::cout << "\nCosts:\n";
        for (size_t i = 0; i <costs.size(); i++) {
            for (size_t j = 0; j <costs.size();j++) {
                std::cout << costs[i][j] << " ";
            }
            std::cout<<"\n";
        }
    }
};
