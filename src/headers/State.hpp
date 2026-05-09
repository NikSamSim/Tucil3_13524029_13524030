#pragma once

#include <string>

struct State {
    int x;
    int y;
    
    int next_number;
    
    int g_cost;
    int h_cost;
    int real_cost;
    
    std::string path;

    State(int _x, int _y, int _next_number, int _g, int _h, int _real_cost, std::string _path)
        : x(_x), y(_y), next_number(_next_number), g_cost(_g), h_cost(_h), real_cost(_real_cost), path(_path) {}

    int f_cost() const {
        return g_cost + h_cost;
    }

    bool operator>(const State& other) const {
        if (this->f_cost() == other.f_cost()) {
            return this->h_cost > other.h_cost;
        }
        return this->f_cost() > other.f_cost();
    }

    // buat make unordered_set
    bool operator==(const State& other) const {
        return (this->x == other.x && this->y == other.y && this->next_number == other.next_number);
    }
};

// buat make unordered_set
struct StateHash {
    size_t operator()(const State& s) const {
        return std::hash<int>()(s.x)
             ^ (std::hash<int>()(s.y) << 1)
             ^ (std::hash<int>()(s.next_number) << 2);
    }
};