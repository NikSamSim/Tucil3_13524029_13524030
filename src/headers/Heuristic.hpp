#pragma once
#include "Board.hpp"
class Heuristic {
    public:
        virtual ~Heuristic() = default;
        virtual int calculate(const Board& board, int x, int y, int next_number, const std::vector<std::pair<int, int>>& number_coords) const = 0;
};

class Manhattan :  public Heuristic {
    public:
        int calculate(const Board& board, int x, int y, int next_number, const std::vector<std::pair<int, int>>& number_coords) const override {
            int target_x, target_y;
            if (next_number <= board.max_target_number) {
                target_x = number_coords[next_number].first;
                target_y = number_coords[next_number].second;
            }
            else {
                target_x = board.goal_x;
                target_y = board.goal_y;
            }
            return std::abs(x - target_x) + std::abs(y - target_y);
        }
};

class Euclidean : public Heuristic {
    public:
        int calculate(const Board& board, int x, int y, int next_number, const std::vector<std::pair<int, int>>& number_coords) const override {
            int target_x, target_y;
            if (next_number <= board.max_target_number) {
                target_x = number_coords[next_number].first;
                target_y = number_coords[next_number].second;
            }
            else {
                target_x = board.goal_x;
                target_y = board.goal_y;
            }
            return std::sqrt(std::pow(std::abs(x - target_x),2) + std::pow(std::abs(y - target_y),2));
        }
};

class Chebyshev : public Heuristic {
    public:
        int calculate(const Board& board, int x, int y, int next_number, const std::vector<std::pair<int, int>>& number_coords) const override {
            int target_x, target_y;
            if (next_number <= board.max_target_number) {
                target_x = number_coords[next_number].first;
                target_y = number_coords[next_number].second;
            }
            else {
                target_x = board.goal_x;
                target_y = board.goal_y;
            }
            return std::max(std::abs(x - target_x), std::abs(y - target_y));
        }
};