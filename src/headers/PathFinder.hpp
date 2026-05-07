#pragma once

#include "Board.hpp"
#include "State.hpp"
#include <string>
#include <vector>

enum class AlgoType { UCS, GBFS, ASTAR };

struct PathResult {
    bool success;
    std::string path;
    int total_cost;
    int iterations;
    long long time_ms;
};

class Pathfinder {
private:
    // Simpan koordinat angka 0-9 untuk perhitungan heuristik
    std::vector<std::pair<int, int>> number_coords;

    // peluncuran satu arah
    // true jika pergerakan valid, false jika game over
    bool slide(const Board& board, const State& current, char dir, State& next_state);

    // Fungsi Heuristik 
    int calculate_heuristic(const Board& board, int x, int y, int next_number);

public:
    // Mempersiapkan koordinat sebelum pencarian dimulai
    void initialize(const Board& board);

    // Fungsi pencarian
    PathResult solve(const Board& board, AlgoType type);
};