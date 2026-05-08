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
    double time_ms;
};

class Pathfinder {
    protected:
        // peluncuran satu arah
        // true jika pergerakan valid, false jika game over
        bool slide(const Board& board, const State& current, char dir, State& next_state);

        // Fungsi Heuristik 
        int calculate_heuristic(const Board& board, int x, int y, int next_number);

    public:
        virtual PathResult solve(const Board&) = 0;
        ~Pathfinder() = default;

        // Fungsi pencarian
        PathResult solve(const Board& board, AlgoType type);
};