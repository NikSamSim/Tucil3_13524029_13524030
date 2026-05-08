#pragma once

#include "Board.hpp"
#include "State.hpp"
#include <string>
#include <vector>
#include <queue>
#include <chrono>
#include <cmath>
#include <climits>
#include <iostream>
enum class AlgoType {
    ASTAR,
    UCS,
    GBFS
};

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
        bool foundSolution(const Board& board, const State& state);
    public:
        virtual PathResult solve(const Board&) = 0;
        virtual ~Pathfinder() = default;
};